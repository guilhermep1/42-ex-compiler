#!/bin/sh
# Troca o endereço absoluto (que muda a cada execução) por <base>+deslocamento,
# conferindo se o aluno imprimiu o endereço certo (16 dígitos hex).
exec awk '
/^base: / { up = substr($2, 1, 12); print "base: <buffer> " $3; next }
{
	a = substr($0, 1, 16)
	if (substr($0, 17, 1) == ":" && a ~ /^[0-9a-f]+$/ && length(a) == 16) {
		if (substr(a, 1, 12) == up)
			$0 = "<base>+" substr(a, 13) substr($0, 17)
		else
			$0 = "ENDERECO_ERRADO(" a ")" substr($0, 17)
	}
	print
}'
