#!/usr/bin/env bash
# install.sh - deixa o comando "ftest" disponível em qualquer pasta.
#
#   bash install.sh             instala (adiciona um bloco no ~/.zshrc e/ou ~/.bashrc)
#   bash install.sh --uninstall remove o bloco
#
# Não usa sudo e não mexe em nada fora dos seus arquivos de configuração do shell.

set -u
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BEGIN="# >>> ftest (42-ex-compiler) >>>"
END="# <<< ftest (42-ex-compiler) <<<"

# Arquivos de configuração do shell: o do shell atual e os que já existirem
rcfiles() {
	local list=""
	case "$(basename "${SHELL:-}")" in
		zsh) list="$HOME/.zshrc" ;;
		bash) list="$HOME/.bashrc" ;;
	esac
	for f in "$HOME/.zshrc" "$HOME/.bashrc"; do
		[ -f "$f" ] && case " $list " in *" $f "*) ;; *) list="$list $f" ;; esac
	done
	[ -z "$list" ] && list="$HOME/.zshrc"
	echo $list
}

remove_block() { # remove o bloco antigo, se existir
	[ -f "$1" ] || return 0
	awk -v b="$BEGIN" -v e="$END" '$0 == b { skip = 1; next } $0 == e { skip = 0; next } !skip' "$1" > "$1.ftest.tmp" &&
		cat "$1.ftest.tmp" > "$1" && rm -f "$1.ftest.tmp"
}

if [ "${1:-}" = "--uninstall" ]; then
	for rc in $(rcfiles); do remove_block "$rc" && echo "removido de $rc"; done
	echo "Abra um terminal novo (ou rode: unalias ftest)."
	exit 0
fi

chmod +x "$ROOT/ftest" "$ROOT/install.sh" 2>/dev/null
for rc in $(rcfiles); do
	remove_block "$rc"
	{
		echo "$BEGIN"
		echo "alias ftest=\"$ROOT/ftest\""
		echo "$END"
	} >> "$rc"
	echo "ok: ftest configurado em $rc"
done

echo
echo "Pronto. Para usar já neste terminal, rode:"
echo "    source $(rcfiles | awk '{print $1}')"
echo "(ou abra um terminal novo). Depois teste com:  ftest --help"

# Avisos sobre ferramentas opcionais
command -v cc >/dev/null 2>&1 || echo "!! 'cc' não encontrado: ele é necessário para compilar."
command -v norminette >/dev/null 2>&1 || echo "(opcional) norminette não encontrada: o modo automático pula essa verificação."
command -v hexdump >/dev/null 2>&1 || echo "(opcional) hexdump não encontrado: só é usado na C10 ex03."
exit 0
