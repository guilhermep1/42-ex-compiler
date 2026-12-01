#include <stdio.h>

char	*ft_convert_base(char *nbr, char *base_from, char *base_to);

int	main(void)
{
	printf("%s\n", ft_convert_base("42", "0123456789", "01"));
	printf("%s\n", ft_convert_base("ff", "0123456789abcdef", "0123456789"));
	printf("%s\n", ft_convert_base("  -+-42", "0123456789", "0123456789ABCDEF"));
	printf("%s\n", ft_convert_base("-42", "0123456789", "poneyvif"));
	printf("%d\n", ft_convert_base("42", "0", "01") == NULL);
	return (0);
}
