#include "tlib.h"

int	ft_ultimate_range(int **range, int min, int max);

static void	t(int min, int max)
{
	int	*r;
	int	n;
	int	i;

	r = (int *)0x42;
	n = ft_ultimate_range(&r, min, max);
	printf("ft_ultimate_range(&r, %d, %d) -> retorno %d, r = ", min, max, n);
	if (r == NULL)
		printf("NULL\n");
	else if (r == (int *)0x42)
		printf("(nao alterado)\n");
	else
	{
		printf("{");
		i = 0;
		while (i < n)
		{
			printf("%d%s", r[i], i + 1 < n ? ", " : "");
			i++;
		}
		printf("}\n");
		free(r);
	}
}

int	main(void)
{
	t(0, 5);
	t(-3, 3);
	t(5, 6);
	t(-10, -5);
	t(5, 5);
	t(10, 0);
	t(INT_MAX - 3, INT_MAX);
	return (0);
}
