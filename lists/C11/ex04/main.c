#include <stdio.h>

int	ft_is_sort(int *tab, int length, int (*f)(int, int));

int	cmp(int a, int b)
{
	return (a - b);
}

int	main(void)
{
	int	asc[] = {1, 2, 2, 5};
	int	desc[] = {5, 3, 3, 1};
	int	mixed[] = {1, 3, 2, 4};

	printf("%d\n", ft_is_sort(asc, 4, &cmp));
	printf("%d\n", ft_is_sort(desc, 4, &cmp));
	printf("%d\n", ft_is_sort(mixed, 4, &cmp));
	return (0);
}
