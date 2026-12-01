#!/usr/bin/env bash
# C09 ex00: roda "sh libft_creator.sh" e testa a libft.a gerada.
. "$ROOT/lib/common.sh"
fail=0
FUNCS="ft_putchar ft_swap ft_putstr ft_strlen ft_strcmp"
W="$OUT/lib"; rm -rf "$W"; cp -R "$SD" "$W"
rm -f "$W"/*.o "$W"/*.a

for f in -Wall -Wextra -Werror; do
	grep -q -- "$f" "$W/libft_creator.sh" || { warn "libft_creator.sh não usa a flag $f"; }
done
if ! (cd "$W" && with_timeout sh libft_creator.sh) > "$OUT/creator.txt" 2>&1; then
	ko "sh libft_creator.sh falhou"; tail -n 15 "$OUT/creator.txt" | indent; exit 1
fi
[ -f "$W/libft.a" ] || { ko "sh libft_creator.sh não criou libft.a"; exit 1; }
ok "sh libft_creator.sh criou libft.a"

missing=""
for f in $FUNCS; do
	nm "$W/libft.a" 2>/dev/null | grep -Eq " T _?$f$" || missing="$missing $f"
done
if [ -n "$missing" ]; then ko "funções faltando na libft.a:$missing"; fail=1
else ok "libft.a contém as 5 funções"; fi

bad=$(forbidden_calls "write" "$W/libft.a")
[ -n "$bad" ] && { ko "usa funções não permitidas: $bad (permitidas: write)"; fail=1; }

if "$CC" -Wall -Wextra -I"$ROOT/lib" "$LISTDIR/_shared/main_full.c" "$ROOT/lib/unbuffered.c" \
	"$W/libft.a" -o "$OUT/student" 2> "$OUT/link.txt"; then
	"$CC" -w -I"$ROOT/lib" "$LISTDIR/_shared/main_full.c" "$ROOT/lib/unbuffered.c" \
		"$LISTDIR"/_shared/ft_*.c -o "$OUT/ref"
	with_timeout "$OUT/student" > "$OUT/got.txt" 2>&1; st=$?
	is_crash $st && { ko "execução: $(describe_status $st)"; fail=1; }
	"$OUT/ref" > "$OUT/exp.txt"
	compare_out "$OUT/exp.txt" "$OUT/got.txt" "main de teste linkada com -lft:" || fail=1
else
	ko "não consegui linkar uma main com a libft.a"; head -n 15 "$OUT/link.txt" | indent; fail=1
fi
exit $fail
