#include "tlib.h"

void	ft_rev_int_tab(int *tab, int size);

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
	ft_rev_int_tab(tab, size);
	printf(" -> ");
	pr(tab, size);
	printf("\n");
}

int	main(void)
{
	int	a[] = {1, 2, 3, 4, 5};
	int	b[] = {1, 2, 3, 4};
	int	c[] = {42};
	int	d[] = {-1, 0, INT_MAX, INT_MIN, 7, 7};
	int	e[] = {9, 8};
	int	f[] = {100, 200, 300};

	t(a, 5);
	t(b, 4);
	t(c, 1);
	t(d, 6);
	t(e, 2);
	t(f, 0);
	printf("tamanho 0 nao mexe: %d %d %d\n", f[0], f[1], f[2]);
	return (0);
}
