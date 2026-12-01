#include <stdio.h>

int	ft_is_prime(int nb);

int	main(void)
{
	printf("%d\n", ft_is_prime(7));
	printf("%d\n", ft_is_prime(10));
	printf("%d\n", ft_is_prime(1));
	printf("%d\n", ft_is_prime(2147483647));
	return (0);
}
