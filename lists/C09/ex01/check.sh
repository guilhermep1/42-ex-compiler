#!/usr/bin/env bash
# C09 ex01: pega só o Makefile do aluno e testa com os NOSSOS arquivos
# (srcs/*.c e includes/ft.h), como diz o subject.
. "$ROOT/lib/common.sh"
fail=0
W="$OUT/mk"; rm -rf "$W"; mkdir -p "$W"
cp -R "$EXD/fixture/." "$W/"
cp "$SD/Makefile" "$W/Makefile"
SRCS="ft_putchar ft_swap ft_putstr ft_strlen ft_strcmp"
mk() { (cd "$W" && with_timeout make "$@") > "$OUT/make.txt" 2>&1; }
cc_lines() { grep -E '(^|[ /])(cc|gcc|clang)[[:space:]]' "$OUT/make.txt"; }

# make
if ! mk; then ko "make falhou"; tail -n 15 "$OUT/make.txt" | indent; exit 1; fi
[ -f "$W/libft.a" ] || { ko "make não criou libft.a na raiz do exercício"; exit 1; }
ok "make criou libft.a"

# comandos exibidos, cc com -Wall -Wextra -Werror nessa ordem
if [ -z "$(cc_lines)" ]; then ko "o Makefile não exibe os comandos que executa (tem @ na frente?)"; fail=1
elif cc_lines | grep -vq -- '-Wall -Wextra -Werror'; then
	ko "nem todo cc usa '-Wall -Wextra -Werror' nessa ordem:"; cc_lines | head -n 5 | indent; fail=1
else ok "exibe os comandos, cc com -Wall -Wextra -Werror"; fi

# .o ao lado dos .c
miss=""; for f in $SRCS; do [ -f "$W/srcs/$f.o" ] || miss="$miss srcs/$f.o"; done
if [ -n "$miss" ]; then ko ".o não estão ao lado dos .c (faltando:$miss)"; fail=1
else ok ".o gerados ao lado dos .c em srcs/"; fi

# conteúdo da lib (e curingas)
miss=""; for f in $SRCS; do nm "$W/libft.a" 2>/dev/null | grep -Eq " T _?$f$" || miss="$miss $f"; done
[ -n "$miss" ] && { ko "funções faltando na libft.a:$miss"; fail=1; }
if nm "$W/libft.a" 2>/dev/null | grep -q ft_nao_deveria_estar_na_lib || [ -f "$W/srcs/zz_nao_compilar.o" ]; then
	ko "o Makefile usa curinga: compilou srcs/zz_nao_compilar.c, que não está no subject"; fail=1
else ok "não usa curingas (ignorou um .c extra em srcs/)"; fi

# nada desnecessário
mk
if [ -n "$(cc_lines)" ] || grep -Eq '(^|[ /])ar[[:space:]]' "$OUT/make.txt"; then
	ko "rodar make de novo recompila/refaz a lib sem necessidade:"; head -n 5 "$OUT/make.txt" | indent; fail=1
else ok "make de novo não executa nada"; fi
sleep 1; touch "$W/srcs/ft_swap.c"; mk
n=$(cc_lines | wc -l | tr -d ' ')
if [ "$n" = "1" ] && cc_lines | grep -q ft_swap; then ok "após mudar srcs/ft_swap.c, recompila só ele"
else ko "após mudar srcs/ft_swap.c deveria recompilar só ele (compilou $n arquivo(s))"; cc_lines | head -n 6 | indent; fail=1; fi
[ -f "$W/libft.a" ] || { ko "libft.a sumiu"; fail=1; }

# clean / fclean / re / all / libft.a
mk clean
if [ -n "$(find "$W" -name '*.o' | head -n 1)" ]; then ko "make clean não apagou os .o"; fail=1
elif [ ! -f "$W/libft.a" ]; then ko "make clean apagou a libft.a (só o fclean deveria)"; fail=1
else ok "make clean"; fi
mk fclean
if [ -f "$W/libft.a" ] || [ -n "$(find "$W" -name '*.o' | head -n 1)" ]; then ko "make fclean não apagou tudo"; fail=1
else ok "make fclean"; fi
for rule in all libft.a; do
	if mk "$rule" && [ -f "$W/libft.a" ]; then ok "make $rule"; else ko "make $rule não criou libft.a"; fail=1; fi
	mk fclean
done
mk; touch -t 200001010000 "$W/libft.a"
if mk re && [ -f "$W/libft.a" ] && [ "$(cc_lines | wc -l | tr -d ' ')" = "5" ]; then ok "make re (refaz tudo)"
else ko "make re deveria apagar e recompilar os 5 arquivos"; fail=1; fi

# a lib funciona?
if "$CC" -Wall -Wextra -I"$ROOT/lib" "$LISTDIR/_shared/main_full.c" "$ROOT/lib/unbuffered.c" \
	"$W/libft.a" -o "$OUT/student" 2> "$OUT/link.txt"; then
	"$CC" -w -I"$ROOT/lib" "$LISTDIR/_shared/main_full.c" "$ROOT/lib/unbuffered.c" "$LISTDIR"/_shared/ft_*.c -o "$OUT/ref"
	"$OUT/student" > "$OUT/got.txt" 2>&1; "$OUT/ref" > "$OUT/exp.txt"
	compare_out "$OUT/exp.txt" "$OUT/got.txt" "main de teste linkada com a libft.a:" || fail=1
else ko "não consegui linkar uma main com a libft.a"; fail=1; fi
exit $fail
