#include "tlib.h"

void	ft_div_mod(int a, int b, int *div, int *mod);

static void	t(int a, int b)
{
	int	d;
	int	m;

	d = -1;
	m = -1;
	ft_div_mod(a, b, &d, &m);
	printf("%d / %d -> div=%d mod=%d\n", a, b, d, m);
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
