#include "tlib.h"

int	*ft_range(int min, int max);

static void	t(int min, int max)
{
	int	*r;
	int	i;

	r = ft_range(min, max);
	printf("ft_range(%d, %d) -> ", min, max);
	if (!r)
	{
		printf("NULL\n");
		return ;
	}
	printf("{");
	i = 0;
	while (i < max - min)
	{
		printf("%d%s", r[i], i + 1 < max - min ? ", " : "");
		i++;
	}
	printf("}\n");
	free(r);
}

int	main(void)
{
	t(0, 5);
	t(-3, 3);
	t(5, 6);
	t(10, 20);
	t(-10, -5);
	t(5, 5);
	t(10, 0);
	t(INT_MAX - 3, INT_MAX);
	t(INT_MIN, INT_MIN + 3);
	return (0);
}
