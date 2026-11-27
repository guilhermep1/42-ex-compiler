#include "tlib.h"

int	ft_sqrt(int nb);

int	main(void)
{
	printf("ft_sqrt(%d) = %d\n", -4, ft_sqrt(-4));
	printf("ft_sqrt(%d) = %d\n", 0, ft_sqrt(0));
	printf("ft_sqrt(%d) = %d\n", 1, ft_sqrt(1));
	printf("ft_sqrt(%d) = %d\n", 2, ft_sqrt(2));
	printf("ft_sqrt(%d) = %d\n", 3, ft_sqrt(3));
	printf("ft_sqrt(%d) = %d\n", 4, ft_sqrt(4));
	printf("ft_sqrt(%d) = %d\n", 8, ft_sqrt(8));
	printf("ft_sqrt(%d) = %d\n", 9, ft_sqrt(9));
	printf("ft_sqrt(%d) = %d\n", 15, ft_sqrt(15));
	printf("ft_sqrt(%d) = %d\n", 16, ft_sqrt(16));
	printf("ft_sqrt(%d) = %d\n", 17, ft_sqrt(17));
	printf("ft_sqrt(%d) = %d\n", 25, ft_sqrt(25));
	printf("ft_sqrt(%d) = %d\n", 100, ft_sqrt(100));
	printf("ft_sqrt(%d) = %d\n", 1000000, ft_sqrt(1000000));
	printf("ft_sqrt(%d) = %d\n", 2147395600, ft_sqrt(2147395600));
	printf("ft_sqrt(%d) = %d\n", 2147395601, ft_sqrt(2147395601));
	printf("ft_sqrt(%d) = %d\n", 2147483647, ft_sqrt(2147483647));
	printf("ft_sqrt(%d) = %d\n", INT_MIN, ft_sqrt(INT_MIN));
	return (0);
}
