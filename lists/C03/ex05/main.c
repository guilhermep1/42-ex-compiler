#include <stdio.h>

unsigned int	ft_strlcat(char *dest, char *src, unsigned int size);

int	main(void)
{
	char	dest[20] = "Hello ";
	char	dest2[20] = "Hello ";

	printf("%u\n", ft_strlcat(dest, "World", 20));
	printf("%s\n", dest);
	printf("%u\n", ft_strlcat(dest2, "World", 3));
	printf("%s\n", dest2);
	return (0);
}
