#include "tlib.h"

int	ft_is_prime(int nb);

int	main(void)
{
	printf("ft_is_prime(%d) = %d\n", -7, ft_is_prime(-7));
	printf("ft_is_prime(%d) = %d\n", 0, ft_is_prime(0));
	printf("ft_is_prime(%d) = %d\n", 1, ft_is_prime(1));
	printf("ft_is_prime(%d) = %d\n", 2, ft_is_prime(2));
	printf("ft_is_prime(%d) = %d\n", 3, ft_is_prime(3));
	printf("ft_is_prime(%d) = %d\n", 4, ft_is_prime(4));
	printf("ft_is_prime(%d) = %d\n", 5, ft_is_prime(5));
	printf("ft_is_prime(%d) = %d\n", 9, ft_is_prime(9));
	printf("ft_is_prime(%d) = %d\n", 11, ft_is_prime(11));
	printf("ft_is_prime(%d) = %d\n", 25, ft_is_prime(25));
	printf("ft_is_prime(%d) = %d\n", 97, ft_is_prime(97));
	printf("ft_is_prime(%d) = %d\n", 100, ft_is_prime(100));
	printf("ft_is_prime(%d) = %d\n", 7919, ft_is_prime(7919));
	printf("ft_is_prime(%d) = %d\n", 1000003, ft_is_prime(1000003));
	printf("ft_is_prime(%d) = %d\n", 2147483646, ft_is_prime(2147483646));
	printf("ft_is_prime(%d) = %d\n", 2147483647, ft_is_prime(2147483647));
	printf("ft_is_prime(%d) = %d\n", INT_MIN, ft_is_prime(INT_MIN));
	return (0);
}
