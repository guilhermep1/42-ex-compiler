/*
** Inclui o ft.h do aluno e define as 5 funções com os protótipos do subject.
** Se o ft.h tiver um protótipo diferente, dá erro de compilação
** ("conflicting types"). Se faltar algum, o -Wall avisa no uso abaixo.
*/
#include "ft.h"
#include "ft.h"
#include <unistd.h>
#include <stdio.h>

void	ft_putchar(char c)
{
	write(1, &c, 1);
}

void	ft_swap(int *a, int *b)
{
	int	t;

	t = *a;
	*a = *b;
	*b = t;
}

void	ft_putstr(char *str)
{
	while (*str)
		ft_putchar(*str++);
}

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

int	ft_strcmp(char *s1, char *s2)
{
	while (*s1 && *s1 == *s2)
	{
		s1++;
		s2++;
	}
	return ((unsigned char)*s1 - (unsigned char)*s2);
}

int	main(void)
{
	int	a;
	int	b;

	a = 1;
	b = 2;
	ft_swap(&a, &b);
	ft_putstr("ft.h ok: ");
	printf("%d %d %d %d\n", a, b, ft_strlen("abc"), ft_strcmp("a", "a"));
	return (0);
}
