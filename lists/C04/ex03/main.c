#include <stdio.h>

int	ft_atoi(char *str);

int	main(void)
{
	printf("%d\n", ft_atoi(" ---+--+1234ab567"));
	printf("%d\n", ft_atoi("42"));
	printf("%d\n", ft_atoi("   \t-42abc"));
	printf("%d\n", ft_atoi("abc"));
	return (0);
}
