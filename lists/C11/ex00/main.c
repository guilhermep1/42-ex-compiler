#include <stdio.h>

void	ft_foreach(int *tab, int length, void (*f)(int));

void	print(int n)
{
	printf("%d\n", n);
}

int	main(void)
{
	int	tab[] = {1, 2, 3, 42};

	ft_foreach(tab, 4, &print);
	return (0);
}
