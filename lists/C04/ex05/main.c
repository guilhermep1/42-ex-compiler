#include <stdio.h>

int	ft_atoi_base(char *str, char *base);

int	main(void)
{
	printf("%d\n", ft_atoi_base("101010", "01"));
	printf("%d\n", ft_atoi_base("  -ff", "0123456789abcdef"));
	printf("%d\n", ft_atoi_base("42", "0+1"));
	return (0);
}
