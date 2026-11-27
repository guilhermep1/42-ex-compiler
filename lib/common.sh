# Funções compartilhadas pelo ftest e pelos check.sh dos exercícios.
# shellcheck shell=bash

if [ -t 1 ]; then
	R=$'\033[31m'; G=$'\033[32m'; Y=$'\033[33m'; B=$'\033[34m'; D=$'\033[2m'; N=$'\033[0m'
else
	R=; G=; Y=; B=; D=; N=
fi
TIMEOUT_SECS="${TIMEOUT_SECS:-${FTEST_TIMEOUT:-5}}"

ok()   { echo "  ${G}OK${N}  $*"; }
ko()   { echo "  ${R}KO${N}  $*"; }
warn() { echo "  ${Y}!!${N}  $*"; }
info() { echo "      ${D}$*${N}"; }
indent() { sed 's/^/      /'; }

# with_timeout <cmd...>: roda o comando com limite de tempo (Linux e macOS)
with_timeout() {
	if command -v timeout >/dev/null 2>&1; then
		timeout "$TIMEOUT_SECS" "$@"
	elif command -v gtimeout >/dev/null 2>&1; then
		gtimeout "$TIMEOUT_SECS" "$@"
	else # macOS sem coreutils: perl sempre está lá
		perl -e 'alarm shift; exec @ARGV or exit 127' "$TIMEOUT_SECS" "$@"
	fi
}

describe_status() { # código de saída -> texto
	case "$1" in
		124|142) echo "TIMEOUT (${TIMEOUT_SECS}s) - loop infinito ou lento demais?" ;;
		134) echo "ABORT (SIGABRT - double free? malloc corrompido?)" ;;
		136) echo "FPE (divisão por zero?)" ;;
		138) echo "BUS ERROR" ;;
		139) echo "SEGFAULT" ;;
		*) echo "saiu com código $1" ;;
	esac
}

is_crash() { case "$1" in 124|134|136|138|139|142) return 0 ;; esac; return 1; }

show_file() { # mostra arquivo no estilo cat -e, cortando linhas/qtd longas
	cat -e "$1" | cut -c1-220 | head -n "${2:-25}" | indent
	local n; n=$(wc -l < "$1" | tr -d ' ')
	[ "$n" -gt "${2:-25}" ] && info "... ($n linhas no total)"
	return 0
}

show_diff() { # mostra só as linhas diferentes (formato cat -e)
	cat -e "$1" > "$1.e"; cat -e "$2" > "$2.e"
	local total; total=$(diff "$1.e" "$2.e" | grep -c '^[<>]')
	info "(linhas no formato cat -e: \$ = fim de linha)"
	diff "$1.e" "$2.e" | grep '^[<>]' | head -n 30 | cut -c1-220 | while IFS= read -r l; do
		case "$l" in
			"<"*) echo "      ${G}esperado:${N} ${l#< }" ;;
			">"*) echo "      ${R}recebido:${N} ${l#> }" ;;
		esac
	done
	[ "$total" -gt 30 ] && info "... ($total linhas diferentes no total)"
	return 0
}

# forbidden_calls "<permitidas>" <objetos ou binário...>
# Lista as funções externas chamadas que não estão entre as permitidas.
# Funções definidas nos próprios arquivos do aluno não contam.
forbidden_calls() {
	local allowed=" $1 "; shift
	nm "$@" 2>/dev/null | awk '
		$1 == "U" || $1 == "w" { u[$2] = 1; next }
		NF >= 3 && $2 ~ /^[TDBRSCVWtdbrs]$/ { d[$3] = 1 }
		END { for (s in u) if (!(s in d)) print s }' |
	while read -r sym; do
		sym="${sym%%@*}"
		[ "$(uname)" = "Darwin" ] && sym="${sym#_}"
		case "$sym" in _*|""|dyld_stub_binder) continue ;; esac  # internos
		case "$allowed" in *" $sym "*) ;; *) echo "$sym" ;; esac
	done | sort -u | tr '\n' ' '
}

# compare_out <esperado> <recebido> [descrição]: OK/KO com as linhas diferentes
compare_out() {
	if cmp -s "$1" "$2"; then
		ok "${3:-saída idêntica à esperada}"
		[ "${SHOW:-0}" = "1" ] && show_file "$2" 60
		return 0
	fi
	ko "${3:-saída} diferente da esperada"
	show_diff "$1" "$2"
	return 1
}

# show_diff_by_cmd <esperado> <recebido>: para saídas com vários comandos
# ("$ comando" + saída), mostra só os comandos cuja saída difere.
show_diff_by_cmd() {
	local d; d="$(dirname "$1")/blocks"; rm -rf "$d"; mkdir -p "$d"
	awk -v out="$d/exp" '/^\$ /{if (f) close(f); n++} {f = out "." n; print > f}' "$1"
	awk -v out="$d/got" '/^\$ /{if (f) close(f); n++} {f = out "." n; print > f}' "$2"
	local i=1 shown=0 total=0 cmd
	while [ -f "$d/exp.$i" ] || [ -f "$d/got.$i" ]; do
		touch "$d/exp.$i" "$d/got.$i"
		if ! cmp -s "$d/exp.$i" "$d/got.$i"; then
			total=$((total + 1))
			if [ $shown -lt 6 ]; then
				cmd=$(head -n 1 "$d/exp.$i")
				echo "      ${B}${cmd}${N}"
				tail -n +2 "$d/exp.$i" > "$d/e"; tail -n +2 "$d/got.$i" > "$d/g"
				show_diff "$d/e" "$d/g" | grep -v 'linhas no formato' | head -n 12
				shown=$((shown + 1))
			fi
		fi
		i=$((i + 1))
	done
	info "(formato cat -e: \$ = fim de linha)"
	[ $total -gt $shown ] && info "... $total comandos com saída diferente no total"
	return 0
}
