#include "tlib.h"

int	ft_find_next_prime(int nb);

int	main(void)
{
	printf("ft_find_next_prime(%d) = %d\n", -10, ft_find_next_prime(-10));
	printf("ft_find_next_prime(%d) = %d\n", 0, ft_find_next_prime(0));
	printf("ft_find_next_prime(%d) = %d\n", 1, ft_find_next_prime(1));
	printf("ft_find_next_prime(%d) = %d\n", 2, ft_find_next_prime(2));
	printf("ft_find_next_prime(%d) = %d\n", 3, ft_find_next_prime(3));
	printf("ft_find_next_prime(%d) = %d\n", 4, ft_find_next_prime(4));
	printf("ft_find_next_prime(%d) = %d\n", 8, ft_find_next_prime(8));
	printf("ft_find_next_prime(%d) = %d\n", 14, ft_find_next_prime(14));
	printf("ft_find_next_prime(%d) = %d\n", 90, ft_find_next_prime(90));
	printf("ft_find_next_prime(%d) = %d\n", 7918, ft_find_next_prime(7918));
	printf("ft_find_next_prime(%d) = %d\n", 1000000, ft_find_next_prime(1000000));
	printf("ft_find_next_prime(%d) = %d\n", 2147483629, ft_find_next_prime(2147483629));
	printf("ft_find_next_prime(%d) = %d\n", 2147483647, ft_find_next_prime(2147483647));
	return (0);
}
