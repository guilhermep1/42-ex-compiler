#include <stdio.h>

int	ft_strcmp(char *s1, char *s2);

/* Cada linha deve imprimir 1 (só o sinal do retorno importa) */
int	main(void)
{
	printf("%d\n", ft_strcmp("abc", "abc") == 0);
	printf("%d\n", ft_strcmp("abc", "abd") < 0);
	printf("%d\n", ft_strcmp("abd", "abc") > 0);
	printf("%d\n", ft_strcmp("ab", "abc") < 0);
	return (0);
}
