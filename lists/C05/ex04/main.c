#include <stdio.h>

int	ft_fibonacci(int nb);

int	main(void)
{
	printf("%d\n", ft_fibonacci(10));
	printf("%d\n", ft_fibonacci(0));
	printf("%d\n", ft_fibonacci(1));
	printf("%d\n", ft_fibonacci(-1));
	return (0);
}
