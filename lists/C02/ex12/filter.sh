#!/bin/sh
# O endereço impresso muda a cada execução. Este filtro troca cada endereço
# pela distância (em hexadecimal) até o início da memória impressa:
#     00007ffd5e1c3a40: 426f ...   ->   +0000: 426f ...
#     00007ffd5e1c3a50: 6368 ...   ->   +0010: 6368 ...
# Se o endereço não tiver 16 dígitos hexa ou estiver fora do lugar, a linha
# vira ENDERECO_ERRADO(...).
exec awk '
function hex2num(h,    i, n, c) {
	if (length(h) != 16) return -1
	n = 0
	for (i = 1; i <= 16; i++) {
		c = index("0123456789abcdef", substr(h, i, 1)) - 1
		if (c < 0) return -1
		n = n * 16 + c
	}
	return n
}
/^base: / { base = hex2num($2); have = 1; print "base: <buffer> " $3; next }
{
	a = substr($0, 1, 16)
	if (substr($0, 17, 1) == ":" && a ~ /^[0-9a-zA-Z]+$/) {
		v = hex2num(a)
		if (v >= 0 && !have) { base = v; have = 1 }
		d = v - base
		if (v < 0 || d < 0 || d > 65535)
			$0 = "ENDERECO_ERRADO(" a ")" substr($0, 17)
		else
			$0 = sprintf("+%04x", d) substr($0, 17)
	}
	print
}'
