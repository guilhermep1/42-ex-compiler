/*
** Linkado em todo binário de teste: deixa o stdout sem buffer para que
** printf (da main) e write (do aluno) saiam na ordem certa, mesmo com a
** saída redirecionada para arquivo.
*/
#include <stdio.h>

__attribute__((constructor))
static void	ftest_unbuffered(void)
{
	setvbuf(stdout, NULL, _IONBF, 0);
}
