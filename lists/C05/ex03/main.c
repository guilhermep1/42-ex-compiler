#include "tlib.h"

int	ft_recursive_power(int nb, int power);

int	main(void)
{
	printf("ft_recursive_power(2, 10) = %d\n", ft_recursive_power(2, 10));
	printf("ft_recursive_power(2, 0) = %d\n", ft_recursive_power(2, 0));
	printf("ft_recursive_power(0, 0) = %d\n", ft_recursive_power(0, 0));
	printf("ft_recursive_power(0, 5) = %d\n", ft_recursive_power(0, 5));
	printf("ft_recursive_power(5, 1) = %d\n", ft_recursive_power(5, 1));
	printf("ft_recursive_power(-2, 3) = %d\n", ft_recursive_power(-2, 3));
	printf("ft_recursive_power(-2, 4) = %d\n", ft_recursive_power(-2, 4));
	printf("ft_recursive_power(3, -1) = %d\n", ft_recursive_power(3, -1));
	printf("ft_recursive_power(0, -1) = %d\n", ft_recursive_power(0, -1));
	printf("ft_recursive_power(10, 9) = %d\n", ft_recursive_power(10, 9));
	printf("ft_recursive_power(1, 1000) = %d\n", ft_recursive_power(1, 1000));
	printf("ft_recursive_power(-1, 999) = %d\n", ft_recursive_power(-1, 999));
	printf("ft_recursive_power(7, 2) = %d\n", ft_recursive_power(7, 2));
	return (0);
}
