# shellcheck shell=bash
# ftest pull / ftest clean: modo "às claras" para corrigir junto com o aluno.
#
#   ftest pull <LISTA> [exNN] [pasta]   copia a main de teste e a saída esperada
#                                       para a pasta do exercício (padrão: pasta
#                                       atual; exNN padrão: nome da pasta atual)
#   ftest clean [pasta]                 apaga o que o pull criou
#
# Nada é compilado nem executado na pasta do aluno: o pull só copia arquivos
# e mostra os comandos para você digitar.

MANIFEST=".ftest_criados"

pull_usage() {
	cat <<EOF
Uso:
  ftest pull <LISTA> [exNN] [pasta]   (ex.: dentro de ex07/:  ftest pull C00 ex07)
  ftest clean [pasta]

O pull coloca na pasta do exercício:
  ftest_main.c         main de teste, legível, com a saída esperada no fim
  ftest_esperado.txt   a saída esperada, para conferir com diff
  (e, quando o exercício precisa, ftest_comandos.sh, ftest_arquivos/, ...)
EOF
}

# Normaliza "7", "07", "ex7", "x07", "EX07" -> ex07
norm_ex() {
	local d; d=$(echo "$1" | tr -cd '0-9')
	[ -z "$d" ] && return 1
	printf 'ex%02d' "$((10#$d))"
}

# Copia a main substituindo os includes de helpers do tester pelo conteúdo
# deles, para a main ficar autocontida (a pessoa vê tudo que roda).
INLINED=" "
inline_file() {
	local line inc path
	while IFS= read -r line || [ -n "$line" ]; do
		if [[ "$line" =~ ^#[[:space:]]*include[[:space:]]+\"(tlib\.h|[a-z_]+_util\.h)\" ]]; then
			inc="${BASH_REMATCH[1]}"
			case "$INLINED" in *" $inc "*) continue ;; esac
			INLINED="$INLINED$inc "
			path="$ROOT/lib/$inc"; [ -f "$path" ] || path="$LISTDIR/_shared/$inc"
			echo "/* ---------- início de $inc (funções auxiliares de impressão: não testam nada) ---------- */"
			inline_file "$path"
			echo "/* ---------- fim de $inc ---------- */"
		else
			printf '%s\n' "$line"
		fi
	done < "$1"
}

# Remove as funções auxiliares (static inline) que a main não usa, para o
# código ficar menor e não dar -Wunused-function no clang.
prune_helpers() {
	local f="$1" changed=1 name
	while [ $changed -eq 1 ]; do
		changed=0
		for name in $(grep -E '^static inline ' "$f" | sed -E 's/.*[[:space:]*]([A-Za-z_][A-Za-z0-9_]*)\(.*/\1/'); do
			# apaga a função (e o comentário logo acima dela) numa cópia...
			awk -v n="$name" '
				function flush() { if (nb) printf "%s", buf; buf = ""; nb = 0 }
				skip == 1 { if ($0 == "}") skip = 2; next }
				skip == 2 { skip = 0; if ($0 == "") next }
				incom { buf = buf $0 "\n"; nb++; if ($0 ~ /\*\//) incom = 0; next }
				/^\/\*/ && !/^\/\* -+/ { flush(); buf = $0 "\n"; nb = 1; if ($0 !~ /\*\//) incom = 1; next }
				$0 ~ "^static inline .*[ \t*]" n "\\(" { buf = ""; nb = 0; skip = 1; next }
				{ flush(); print }
				END { flush() }' "$f" > "$f.tmp"
			# ...e, se o nome não aparece em mais nenhum lugar, fica com a cópia
			if ! grep -qw "$name" "$f.tmp"; then mv "$f.tmp" "$f"; changed=1; fi
		done
	done
	rm -f "$f.tmp"
}

# Coloca setvbuf no começo da main (depois das declarações), se ela usa printf.
add_setvbuf() {
	# Só é preciso quando a função do aluno escreve com write e a main usa
	# printf ANTES da última chamada dela (senão a ordem já sai certa).
	local funcs="" f first_printf last_call
	for f in $FILE; do case "$f" in *.c) funcs="$funcs|$(basename "$f" .c)" ;; esac; done
	funcs="${funcs#|}"
	first_printf=$(grep -nE '(^|[^A-Za-z0-9_])printf[[:space:]]*\(' "$1" | head -n 1 | cut -d: -f1)
	last_call=$(grep -nE "(^|[^A-Za-z0-9_])($funcs)[[:space:]]*\(" "$1" | grep -v printf | tail -n 1 | cut -d: -f1)
	case " $ALLOWED " in *" write "*) ;; *) cat "$1"; return ;; esac
	if [ -z "$funcs" ] || [ -z "$first_printf" ] || [ -z "$last_call" ] || [ "$first_printf" -ge "$last_call" ]; then
		cat "$1"; return
	fi
	if ! grep -q '<stdio.h>' "$1"; then
		awk '!done && /^#[ \t]*include/ { print "#include <stdio.h>"; done = 1 } { print }' "$1" > "$1.tmp" && mv "$1.tmp" "$1"
	fi
	awk '
	state == 0 && /^int[ \t]+main[ \t]*\(/ { state = 1 }
	state == 1 && /^\{/ { print; state = 2; next }
	state == 2 && /^\t[A-Za-z_][A-Za-z0-9_ \t\*]*[ \t\*]+[A-Za-z_][A-Za-z0-9_]*(\[[^]]*\])*( = .*)?;$/ && !/return|printf|\(/ { print; next }
	state == 2 && /^\t(char|int)[ \t]+\*?[A-Za-z_][A-Za-z0-9_]*\[\] = \{.*\};$/ { print; next }
	state == 2 {
		if ($0 == "") print
		print "\t/* sem buffer: printf (da main) e write (do aluno) saem na ordem certa */"
		print "\tsetvbuf(stdout, NULL, _IONBF, 0);"
		if ($0 != "") print
		state = 3; next
	}
	{ print }' "$1"
}

# Comentário com a saída esperada (formato cat -e), seguro dentro de /* */
expected_comment() {
	local exp="$1" note="$2" n
	n=$(wc -l < "$exp" | tr -d ' ')
	echo
	echo "/*"
	echo "** SAÍDA ESPERADA (a mesma do ftest_esperado.txt)"
	echo "** Formato do cat -e: \$ marca o fim de cada linha."
	[ -n "$note" ] && echo "** $note"
	echo "**"
	cat -e "$exp" | head -n 60 | cut -c1-150 | sed 's|\*/|*\\/|g; s|/\*|/\\*|g; s|^|** |'
	[ "$n" -gt 60 ] && echo "** ... ($n linhas no total: veja o ftest_esperado.txt)"
	echo "*/"
}

# Script com os comandos de teste (programas / mains que recebem argumentos)
make_commands_script() {
	local out="$1" bin="$2" has_files="$3" line shown p
	if [ "$has_files" = "1" ]; then p="../$bin"; else p="./$bin"; fi
	{
		echo "#!/bin/sh"
		echo "# Comandos de teste do ftest: $LIST $EX"
		echo "# Uso: sh ftest_comandos.sh | diff - ftest_esperado.txt && echo OK"
		echo "# O stdout de cada comando é comparado. Mensagens de erro (stderr)"
		echo "# aparecem na tela e não entram na comparação."
		echo
		if [ "$has_files" = "1" ]; then
			echo "cd \"\$(dirname \"\$0\")/ftest_arquivos\" || exit 1"
		else
			echo "cd \"\$(dirname \"\$0\")\" || exit 1"
		fi
		echo "P=$p"
		echo
		while IFS= read -r line || [ -n "$line" ]; do
			case "$line" in ''|'#'*) continue ;; esac
			shown="${line//\$P/$p}"
			printf "echo '\$ %s'\n" "${shown//\'/\'\\\'\'}"
			printf '{ %s ; } < /dev/null\n' "$line"
			echo "echo"
		done < "$EXD/tests"
	} > "$out"
}

# Grava arquivo no destino e registra no manifesto (para o clean)
track() { echo "$1" >> "$DEST/$MANIFEST"; }

place() { # place <origem> <nome no destino>
	if [ -e "$DEST/$2" ] && ! grep -qx "$2" "$DEST/$MANIFEST" 2>/dev/null; then
		warn "$2 já existe na pasta e não foi sobrescrito"
		return 1
	fi
	rm -rf "${DEST:?}/${2:?}"
	cp -R "$1" "$DEST/$2"
	grep -qx "$2" "$DEST/$MANIFEST" 2>/dev/null || track "$2"
}

ftest_clean() {
	DEST="$(cd "${1:-.}" && pwd)" || exit 2
	if [ ! -f "$DEST/$MANIFEST" ]; then echo "Nada para limpar em $DEST"; return 0; fi
	while IFS= read -r f; do
		case "$f" in ''|*/*|..*) continue ;; esac
		rm -rf "${DEST:?}/${f:?}" && echo "  removido: $f"
	done < "$DEST/$MANIFEST"
	rm -f "${DEST:?}/$MANIFEST"
	# objetos/executáveis do teste
	[ -f "$DEST/a.out" ] && rm -f "$DEST/a.out" && echo "  removido: a.out"
	[ -f "$DEST/ftest_main.o" ] && rm -f "$DEST/ftest_main.o" && echo "  removido: ftest_main.o"
	return 0
}

ftest_pull() {
	[ $# -lt 1 ] && { pull_usage; exit 2; }
	LIST="$(echo "$1" | tr '[:lower:]' '[:upper:]')"; shift
	LISTDIR="$ROOT/lists/$LIST"
	[ -d "$LISTDIR" ] || { echo "${R}Lista '$LIST' não existe (disponíveis: $(ls "$ROOT/lists" | tr '\n' ' '))${N}"; exit 2; }
	local exarg="" dest="."
	if [ $# -ge 1 ] && echo "$1" | grep -Eiq '^(ex|x|e)?[0-9]{1,2}$'; then
		exarg="$1"; shift
	fi
	[ $# -ge 1 ] && dest="$1"
	DEST="$(cd "$dest" 2>/dev/null && pwd)" || { echo "${R}Pasta '$dest' não existe${N}"; exit 2; }
	[ -z "$exarg" ] && exarg="$(basename "$DEST")"
	EX="$(norm_ex "$exarg")" || { echo "${R}Diga o exercício (ex.: ftest pull $LIST ex07)${N}"; exit 2; }
	EXD="$LISTDIR/$EX"
	[ -f "$EXD/config" ] || { echo "${R}$LIST não tem o exercício $EX${N}"; exit 2; }

	FILE=""; ALLOWED=""; FILTER=""; TYPE="func"; PROVIDE=""; BUILD="cc"; BIN="a.out"; PULL_MODE=""
	TITLE=""; STDERR="strict"; SHOW_STDERR=0; PROVIDED_FUNCS=""; REQUIRES=""; EXTRA_OK=0; NORM_RULES=""; NOTE=""
	PULL_COMPILE_ONLY=0
	# shellcheck disable=SC1090
	. "$EXD/config"

	PULL_TMP="$(mktemp -d "${TMPDIR:-/tmp}/ftest_pull.XXXXXX")"
	trap 'rm -rf "$PULL_TMP"' EXIT
	local tmp="$PULL_TMP"

	echo "${B}== ftest pull: $LIST $EX ${TITLE:-$FILE}${N}"
	echo "${D}   destino: $DEST${N}"

	# Arquivos de entrega presentes?
	local f missing=""
	for f in $FILE; do [ -f "$DEST/$f" ] || missing="$missing $f"; done
	[ -n "$missing" ] && warn "não encontrei na pasta:$missing (confira se está na pasta certa)"

	case "${PULL_MODE:-$TYPE}" in
		func) pull_func "$tmp" ;;
		prog) pull_prog "$tmp" ;;
		libft) pull_libft "$tmp" ;;
		makefile) pull_makefile "$tmp" ;;
		*) echo "${R}Este exercício não tem modo pull${N}"; exit 1 ;;
	esac
}

# Compila uma main com a referência, num diretório temporário
build_ref_with_main() { # <main> <saída>
	local main="$1" out="$2" inc=() srcs=() f
	for f in $PROVIDE; do
		case "$f" in
			*.h) inc+=("-I$(cd "$EXD/$(dirname "$f")" && pwd)") ;;
			*.c) srcs+=("$EXD/$f") ;;
		esac
	done
	[ -d "$EXD/ref" ] && inc+=("-I$EXD/ref")
	[ -d "$LISTDIR/_shared" ] && inc+=("-I$LISTDIR/_shared")
	if [ -f "$EXD/ref.c" ]; then srcs+=("$EXD/ref.c")
	elif [ -d "$EXD/ref" ]; then for f in "$EXD"/ref/*.c; do [ -f "$f" ] && srcs+=("$f"); done; fi
	"$CC" -w "${inc[@]+"${inc[@]}"}" "$main" "${srcs[@]+"${srcs[@]}"}" -o "$out" 2> "$out.log"
}

# Gera ftest_main.c (+ esperado) a partir da main do exercício
make_visible_main() { # <main original> <tmp> <nota>
	local src="$1" tmp="$2" note="${3:-}"
	{
		echo "/* ftest: main de teste de $LIST $EX (saída esperada no fim do arquivo) */"
		echo
		inline_file "$src"
	} > "$tmp/m1.c"
	INLINED=" "
	prune_helpers "$tmp/m1.c"
	add_setvbuf "$tmp/m1.c" > "$tmp/ftest_main.c"
}

print_cmds() {
	echo
	echo "${B}Comandos para rodar junto com o aluno:${N}"
	local l
	for l in "$@"; do echo "   ${G}$l${N}"; done
	echo
	echo "${D}Para apagar os arquivos do teste depois: ftest clean${N}"
}

pull_func() {
	local tmp="$1" f cfiles="" extra="" note=""
	make_visible_main "$EXD/main.c" "$tmp"

	# arquivos que "nós fornecemos" (headers e .c da moulinette)
	for f in $PROVIDE; do
		case "$f" in
			*.h) place "$EXD/$f" "$(basename "$f")" && info "copiado $(basename "$f") (fornecido pelo subject)" ;;
			*.c)
				local name="ftest_$(basename "$f")"
				name="${name/provided_/}"
				# a versão copiada não precisa ser "weak": é a da moulinette
				sed '/__attribute__((weak))/d' "$EXD/$f" > "$tmp/$name"
				place "$tmp/$name" "$name" && extra="$extra $name" &&
					info "copiado $name (a versão da moulinette, como diz o subject)"
				;;
		esac
	done

	if [ "${PULL_COMPILE_ONLY:-0}" = "1" ]; then
		place "$tmp/ftest_main.c" "ftest_main.c" && ok "ftest_main.c"
		print_cmds "cc -Wall -Wextra -Werror -c ftest_main.c && echo OK" "rm -f ftest_main.o"
		info "este exercício é só um header: o teste é ele compilar com os protótipos certos"
		return 0
	fi

	# saída esperada: a mesma ftest_main.c compilada com a referência
	if ! build_ref_with_main "$tmp/ftest_main.c" "$tmp/ref"; then
		echo "${R}Erro interno: a main não compilou com a referência${N}"; cat "$tmp/ref.log"; exit 1
	fi
	if [ -f "$EXD/tests" ]; then
		make_commands_script "$tmp/ftest_comandos.sh" "a.out" 0
		mkdir -p "$tmp/run"; cp "$tmp/ref" "$tmp/run/a.out"; cp "$tmp/ftest_comandos.sh" "$tmp/run/"
		sh "$tmp/run/ftest_comandos.sh" > "$tmp/exp.txt" 2>/dev/null
	else
		(cd "$tmp" && ./ref > "$tmp/exp.txt" 2>/dev/null)
	fi
	if [ -n "$FILTER" ]; then
		"$EXD/$FILTER" < "$tmp/exp.txt" > "$tmp/exp.f" && mv "$tmp/exp.f" "$tmp/exp.txt"
		note="Os endereços mudam a cada execução: o ftest_filtro.sh troca cada um pela distância (em hexa) até o primeiro endereço."
	fi
	{ cat "$tmp/ftest_main.c"; expected_comment "$tmp/exp.txt" "$note"; } > "$tmp/main_final.c"
	place "$tmp/main_final.c" "ftest_main.c" && ok "ftest_main.c"
	place "$tmp/exp.txt" "ftest_esperado.txt" && ok "ftest_esperado.txt"
	[ -n "$FILTER" ] && place "$EXD/$FILTER" "ftest_filtro.sh" && ok "ftest_filtro.sh"
	[ -f "$EXD/tests" ] && place "$tmp/ftest_comandos.sh" "ftest_comandos.sh" && ok "ftest_comandos.sh"

	for f in $FILE; do case "$f" in *.c) cfiles="$cfiles $f" ;; esac; done
	for f in $FILE; do
		case "$f" in *.c) ;; *) continue ;; esac
		if [ -f "$DEST/$f" ] && "$CC" -fpreprocessed -dD -E "$DEST/$f" 2>/dev/null | grep -Eq '(^|[^A-Za-z0-9_])main[[:space:]]*\('; then
			warn "$f tem uma main ativa: peça para o aluno comentá-la, senão vai dar 'multiple definition of main'"
		fi
	done
	local cc="cc -Wall -Wextra -Werror${cfiles}${extra} ftest_main.c"
	if [ -f "$EXD/tests" ]; then
		print_cmds "$cc" "sh ftest_comandos.sh" "sh ftest_comandos.sh | diff - ftest_esperado.txt && echo OK"
	elif [ -n "$FILTER" ]; then
		print_cmds "$cc" "./a.out | cat -e" "./a.out | sh ftest_filtro.sh | diff - ftest_esperado.txt && echo OK"
	else
		print_cmds "$cc" "./a.out | cat -e" "./a.out | diff - ftest_esperado.txt && echo OK"
	fi
	info "funções permitidas no subject: ${ALLOWED:-nenhuma}"
	[ -n "$NOTE" ] && warn "$NOTE"
	return 0
}

pull_prog() {
	local tmp="$1" has_files=0 f
	[ -d "$EXD/files" ] && has_files=1
	for req in $REQUIRES; do
		command -v "$req" >/dev/null 2>&1 || { echo "${R}A referência usa o comando '$req', que não está instalado${N}"; exit 1; }
	done
	make_commands_script "$tmp/ftest_comandos.sh" "$BIN" "$has_files"
	# esperado: os mesmos comandos com a referência
	mkdir -p "$tmp/run"
	if [ -f "$EXD/ref.sh" ]; then cp "$EXD/ref.sh" "$tmp/run/$BIN"; chmod +x "$tmp/run/$BIN"
	elif [ -f "$EXD/ref.c" ]; then "$CC" -w "$EXD/ref.c" -o "$tmp/run/$BIN" || exit 1
	else "$CC" -w "$EXD"/ref/*.c -o "$tmp/run/$BIN" || exit 1; fi
	cp "$tmp/ftest_comandos.sh" "$tmp/run/"
	if [ $has_files -eq 1 ]; then
		mkdir -p "$tmp/run/ftest_arquivos"; cp -R "$EXD/files/." "$tmp/run/ftest_arquivos/"
	fi
	sh "$tmp/run/ftest_comandos.sh" > "$tmp/exp.txt" 2>/dev/null
	place "$tmp/ftest_comandos.sh" "ftest_comandos.sh" && ok "ftest_comandos.sh (os comandos de teste)"
	place "$tmp/exp.txt" "ftest_esperado.txt" && ok "ftest_esperado.txt"
	if [ $has_files -eq 1 ]; then
		place "$EXD/files" "ftest_arquivos" && ok "ftest_arquivos/ (arquivos usados nos testes)"
	fi
	if [ -f "$EXD/ref.sh" ]; then
		info "a saída esperada foi gerada com o comando do próprio sistema: $(grep exec "$EXD/ref.sh" | awk '{print $2}')"
	fi

	local build cfiles="" cmds=()
	if [ "$BUILD" = "make" ]; then
		cmds=("make" "sh ftest_comandos.sh" "sh ftest_comandos.sh | diff - ftest_esperado.txt && echo OK"
			"make clean && ls        # os .o sumiram?" "make fclean && ls       # o $BIN sumiu?")
	else
		for f in $FILE; do case "$f" in *.c) cfiles="$cfiles $f" ;; esac; done
		cmds=("cc -Wall -Wextra -Werror$cfiles" "sh ftest_comandos.sh" "sh ftest_comandos.sh | diff - ftest_esperado.txt && echo OK")
	fi
	print_cmds "${cmds[@]}"
	info "funções permitidas no subject: ${ALLOWED:-nenhuma}"
	return 0
}

# C09 ex00: libft_creator.sh
pull_libft() {
	local tmp="$1"
	make_visible_main "$LISTDIR/_shared/main.c" "$tmp"
	"$CC" -w "$tmp/ftest_main.c" "$LISTDIR"/_shared/ft_*.c -o "$tmp/ref" || exit 1
	"$tmp/ref" > "$tmp/exp.txt" 2>/dev/null
	{ cat "$tmp/ftest_main.c"; expected_comment "$tmp/exp.txt" ""; } > "$tmp/main_final.c"
	place "$tmp/main_final.c" "ftest_main.c" && ok "ftest_main.c"
	place "$tmp/exp.txt" "ftest_esperado.txt" && ok "ftest_esperado.txt"
	print_cmds "sh libft_creator.sh" "ls                       # a libft.a foi criada?" \
		"nm libft.a | grep ' T '  # as 5 funções estão na lib?" \
		"cc -Wall -Wextra -Werror ftest_main.c -L. -lft" \
		"./a.out | diff - ftest_esperado.txt && echo OK"
}

# C09 ex01: Makefile testado com os nossos arquivos
pull_makefile() {
	local tmp="$1" d="ftest_makefile"
	mkdir -p "$tmp/$d"; cp -R "$EXD/fixture/." "$tmp/$d/"
	[ -f "$DEST/Makefile" ] && cp "$DEST/Makefile" "$tmp/$d/Makefile"
	make_visible_main "$LISTDIR/_shared/main.c" "$tmp"
	"$CC" -w "$tmp/ftest_main.c" "$LISTDIR"/_shared/ft_*.c -o "$tmp/ref" || exit 1
	"$tmp/ref" > "$tmp/exp.txt" 2>/dev/null
	{ cat "$tmp/ftest_main.c"; expected_comment "$tmp/exp.txt" ""; } > "$tmp/$d/ftest_main.c"
	cp "$tmp/exp.txt" "$tmp/$d/ftest_esperado.txt"
	place "$tmp/$d" "$d" && ok "$d/ (cópia do Makefile do aluno + os NOSSOS srcs/ e includes/)"
	info "o subject diz que o Makefile é testado com os arquivos da moulinette;"
	info "em srcs/ há um zz_nao_compilar.c de propósito: se entrar na lib, o Makefile usa curinga"
	print_cmds "cd ftest_makefile" \
		"make                     # mostra os comandos? cc -Wall -Wextra -Werror nessa ordem?" \
		"ls srcs                  # os .o estão ao lado dos .c? o zz_nao_compilar.o NÃO deve existir" \
		"make                     # de novo: não deve executar nada" \
		"touch srcs/ft_swap.c && make   # deve recompilar só o ft_swap.c" \
		"make clean && ls srcs    # .o apagados, libft.a fica" \
		"make fclean && ls        # libft.a apagada" \
		"make re && make libft.a && make all" \
		"cc -Wall -Wextra -Werror ftest_main.c -L. -lft && ./a.out | diff - ftest_esperado.txt && echo OK"
}
