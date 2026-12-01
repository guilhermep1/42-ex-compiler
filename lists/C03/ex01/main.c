#include <stdio.h>

int	ft_strncmp(char *s1, char *s2, unsigned int n);

/* Cada linha deve imprimir 1 (só o sinal do retorno importa) */
int	main(void)
{
	printf("%d\n", ft_strncmp("abc", "abd", 2) == 0);
	printf("%d\n", ft_strncmp("abc", "abd", 3) < 0);
	printf("%d\n", ft_strncmp("abd", "abc", 10) > 0);
	printf("%d\n", ft_strncmp("xyz", "abc", 0) == 0);
	return (0);
}
