#include "tlib.h"

void	ft_foreach(int *tab, int length, void (*f)(int));

static int	g_calls;

static void	show(int n)
{
	g_calls++;
	printf("[%d]", n);
}

static void	t(int *tab, int length)
{
	g_calls = 0;
	printf("length=%d: ", length);
	ft_foreach(tab, length, &show);
	printf(" (%d chamadas)\n", g_calls);
}

int	main(void)
{
	int	a[] = {1, 2, 3, 4, 5};
	int	b[] = {-42, 0, INT_MAX, INT_MIN};

	t(a, 5);
	t(a, 3);
	t(a, 1);
	t(a, 0);
	t(b, 4);
	return (0);
}
