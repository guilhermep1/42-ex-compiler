#include "tlib.h"

int	ft_recursive_factorial(int nb);

int	main(void)
{
	printf("ft_recursive_factorial(%d) = %d\n", -5, ft_recursive_factorial(-5));
	printf("ft_recursive_factorial(%d) = %d\n", -1, ft_recursive_factorial(-1));
	printf("ft_recursive_factorial(%d) = %d\n", 0, ft_recursive_factorial(0));
	printf("ft_recursive_factorial(%d) = %d\n", 1, ft_recursive_factorial(1));
	printf("ft_recursive_factorial(%d) = %d\n", 2, ft_recursive_factorial(2));
	printf("ft_recursive_factorial(%d) = %d\n", 3, ft_recursive_factorial(3));
	printf("ft_recursive_factorial(%d) = %d\n", 5, ft_recursive_factorial(5));
	printf("ft_recursive_factorial(%d) = %d\n", 10, ft_recursive_factorial(10));
	printf("ft_recursive_factorial(%d) = %d\n", 12, ft_recursive_factorial(12));
	return (0);
}
