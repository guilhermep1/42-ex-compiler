#include "tlib.h"

int	ft_fibonacci(int nb);

int	main(void)
{
	printf("ft_fibonacci(%d) = %d\n", -10, ft_fibonacci(-10));
	printf("ft_fibonacci(%d) = %d\n", -1, ft_fibonacci(-1));
	printf("ft_fibonacci(%d) = %d\n", 0, ft_fibonacci(0));
	printf("ft_fibonacci(%d) = %d\n", 1, ft_fibonacci(1));
	printf("ft_fibonacci(%d) = %d\n", 2, ft_fibonacci(2));
	printf("ft_fibonacci(%d) = %d\n", 3, ft_fibonacci(3));
	printf("ft_fibonacci(%d) = %d\n", 4, ft_fibonacci(4));
	printf("ft_fibonacci(%d) = %d\n", 5, ft_fibonacci(5));
	printf("ft_fibonacci(%d) = %d\n", 10, ft_fibonacci(10));
	printf("ft_fibonacci(%d) = %d\n", 20, ft_fibonacci(20));
	printf("ft_fibonacci(%d) = %d\n", 30, ft_fibonacci(30));
	return (0);
}
