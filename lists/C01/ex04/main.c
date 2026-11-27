#include "tlib.h"

void	ft_ultimate_div_mod(int *a, int *b);

static void	t(int a, int b)
{
	printf("%d / %d -> ", a, b);
	ft_ultimate_div_mod(&a, &b);
	printf("a=%d b=%d\n", a, b);
}

int	main(void)
{
	t(10, 3);
	t(42, 42);
	t(0, 5);
	t(5, 10);
	t(-10, 3);
	t(10, -3);
	t(-10, -3);
	t(INT_MAX, 2);
	t(INT_MIN, 7);
	return (0);
}
