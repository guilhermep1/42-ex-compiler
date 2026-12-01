#include "tlib.h"

int	ft_is_sort(int *tab, int length, int (*f)(int, int));

/* retorna valores "grandes" (não só -1/0/1) de propósito */
static int	cmp(int a, int b)
{
	if (a < b)
		return (-42);
	return (a > b) * 42;
}

static void	t(int *tab, int length)
{
	int	i;

	printf("{");
	i = -1;
	while (++i < length)
		printf("%d%s", tab[i], i + 1 < length ? ", " : "");
	printf("} -> %d\n", ft_is_sort(tab, length, cmp));
}

int	main(void)
{
	int	a[] = {1, 2, 3, 4, 5};
	int	b[] = {1, 1, 2, 2, 3};
	int	c[] = {1, 3, 2, 4, 5};
	int	d[] = {7};
	int	e[] = {INT_MIN, -1, 0, 1, INT_MAX};
	int	f[] = {2, 1, 3};
	int	g[] = {1, 2, 3, 2};
	int	h[] = {5, 4, 3, 2, 1};
	int	k[] = {3, 3, 2, 1, 1};
	int	m[] = {4, 4, 4};

	t(a, 5);
	t(b, 5);
	t(c, 5);
	t(d, 1);
	t(d, 0);
	t(e, 5);
	t(f, 3);
	t(g, 4);
	t(m, 3);
	printf("-- ordem decrescente (a moulinette considera ordenado) --\n");
	t(h, 5);
	t(k, 5);
	return (0);
}
