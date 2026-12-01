#include "tlib.h"

int	*ft_map(int *tab, int length, int (*f)(int));

static int	g_order[16];
static int	g_n;

static int	dbl(int n)
{
	if (g_n < 16)
		g_order[g_n++] = n;
	return (n * 2);
}

static int	neg(int n)
{
	return (-n);
}

static void	t(int *tab, int length, int (*f)(int), char *name)
{
	int	*r;
	int	i;

	g_n = 0;
	r = ft_map(tab, length, f);
	printf("%s length=%d -> ", name, length);
	if (!r)
	{
		printf("NULL\n");
		return ;
	}
	printf("{");
	i = -1;
	while (++i < length)
		printf("%d%s", r[i], i + 1 < length ? ", " : "");
	printf("} novo array: %s", r != tab ? "sim" : "NAO");
	if (f == dbl)
	{
		printf(" ordem das chamadas:");
		i = -1;
		while (++i < g_n)
			printf(" %d", g_order[i]);
	}
	printf("\n");
	if (r != tab)
		free(r);
}

int	main(void)
{
	int	a[] = {1, 2, 3, 4, 5};
	int	b[] = {-42, 0, 7};

	t(a, 5, dbl, "dobro");
	t(b, 3, neg, "negativo");
	t(b, 1, dbl, "dobro");
	printf("original intacto: %d %d %d %d %d\n", a[0], a[1], a[2], a[3], a[4]);
	return (0);
}
