#include <stdio.h>

void	ft_sort_int_tab(int *tab, int size);

int	main(void)
{
	int	tab[] = {5, -2, 9, 0, 3, 3};
	int	i;

	ft_sort_int_tab(tab, 6);
	i = 0;
	while (i < 6)
		printf("%d ", tab[i++]);
	printf("\n");
	return (0);
}
