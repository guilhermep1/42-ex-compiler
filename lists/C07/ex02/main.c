#include <stdio.h>

int	ft_ultimate_range(int **range, int min, int max);

int	main(void)
{
	int	*range;
	int	size;
	int	i;

	size = ft_ultimate_range(&range, 0, 5);
	printf("%d\n", size);
	i = 0;
	while (i < size)
		printf("%d ", range[i++]);
	printf("\n");
	size = ft_ultimate_range(&range, 5, 0);
	printf("%d %d\n", size, range == NULL);
	return (0);
}
