#include "tlib.h"

void	ft_sort_int_tab(int *tab, int size);

static void	pr(int *tab, int size)
{
	int	i;

	printf("{");
	i = 0;
	while (i < size)
	{
		printf("%d%s", tab[i], i + 1 < size ? ", " : "");
		i++;
	}
	printf("}");
}

static void	t(int *tab, int size)
{
	pr(tab, size);
	ft_sort_int_tab(tab, size);
	printf(" -> ");
	pr(tab, size);
	printf("\n");
}

int	main(void)
{
	int	a[] = {5, 4, 3, 2, 1};
	int	b[] = {1, 2, 3, 4, 5};
	int	c[] = {42};
	int	d[] = {3, -1, 3, 0, -1, 3};
	int	e[] = {INT_MAX, 0, INT_MIN, -42, 42};
	int	f[] = {2, 1};
	int	g[] = {7, 7, 7, 7};
	int	h[] = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0, -1, -2, -3, -4, -5};
	int	z[] = {3, 2, 1};

	t(a, 5);
	t(b, 5);
	t(c, 1);
	t(d, 6);
	t(e, 5);
	t(f, 2);
	t(g, 4);
	t(h, 16);
	t(z, 0);
	printf("tamanho 0 nao mexe: %d %d %d\n", z[0], z[1], z[2]);
	return (0);
}
