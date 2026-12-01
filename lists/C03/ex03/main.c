#include <stdio.h>

char	*ft_strncat(char *dest, char *src, unsigned int nb);

int	main(void)
{
	char	dest[50] = "Hello ";

	printf("%s\n", ft_strncat(dest, "World", 3));
	printf("%s\n", ft_strncat(dest, "42", 10));
	return (0);
}
