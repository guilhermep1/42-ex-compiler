#include <stdio.h>

int	*ft_map(int *tab, int length, int (*f)(int));

int	twice(int n)
{
	return (n * 2);
}

int	main(void)
{
	int	tab[] = {1, 2, 3, 42};
	int	*res;
	int	i;

	res = ft_map(tab, 4, &twice);
	i = 0;
	while (i < 4)
		printf("%d ", res[i++]);
	printf("\n");
	return (0);
}
