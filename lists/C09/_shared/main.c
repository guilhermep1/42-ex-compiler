void	ft_putchar(char c);
void	ft_swap(int *a, int *b);
void	ft_putstr(char *str);
int		ft_strlen(char *str);
int		ft_strcmp(char *s1, char *s2);

#include <stdio.h>

int	main(void)
{
	int	a;
	int	b;

	ft_putchar('x');
	ft_putchar('\n');
	ft_putstr("Hello World\n");
	a = 1;
	b = 2;
	ft_swap(&a, &b);
	printf("a = %d, b = %d\n", a, b);
	printf("%d\n", ft_strlen("Hello"));
	printf("%d\n", ft_strcmp("abc", "abc") == 0);
	return (0);
}
