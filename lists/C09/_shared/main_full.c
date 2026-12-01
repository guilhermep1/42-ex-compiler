#include "tlib.h"

void	ft_putchar(char c);
void	ft_swap(int *a, int *b);
void	ft_putstr(char *str);
int		ft_strlen(char *str);
int		ft_strcmp(char *s1, char *s2);

int	main(void)
{
	int	a;
	int	b;

	a = 1;
	b = 2;
	ft_putchar('x');
	ft_putchar('\n');
	ft_swap(&a, &b);
	printf("swap: a=%d b=%d\n", a, b);
	ft_putstr("putstr ok\n");
	printf("strlen: %d %d\n", ft_strlen("Hello"), ft_strlen(""));
	printf("strcmp: %d %d %d\n", t_sign(ft_strcmp("a", "b")),
		t_sign(ft_strcmp("b", "a")), t_sign(ft_strcmp("ab", "ab")));
	return (0);
}
