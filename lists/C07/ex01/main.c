#include <stdio.h>

int	*ft_range(int min, int max);

int	main(void)
{
	int	*tab;
	int	i;

	tab = ft_range(-2, 3);
	i = 0;
	while (i < 5)
		printf("%d ", tab[i++]);
	printf("\n");
	printf("%d\n", ft_range(5, 5) == NULL);
	return (0);
}
