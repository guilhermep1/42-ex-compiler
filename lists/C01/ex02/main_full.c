#include "tlib.h"

void	ft_swap(int *a, int *b);

static void	t(int a, int b)
{
	printf("antes: a=%d b=%d -> ", a, b);
	ft_swap(&a, &b);
	printf("depois: a=%d b=%d\n", a, b);
}

int	main(void)
{
	int	x;

	t(1, 2);
	t(-42, 42);
	t(0, 0);
	t(INT_MAX, INT_MIN);
	x = 7;
	ft_swap(&x, &x);
	printf("mesmo endereco: x=%d\n", x);
	return (0);
}
