#include <stdio.h>

unsigned int	ft_strlcpy(char *dest, char *src, unsigned int size);

int	main(void)
{
	char	dest[20];

	printf("%u\n", ft_strlcpy(dest, "Hello World", 20));
	printf("%s\n", dest);
	printf("%u\n", ft_strlcpy(dest, "Hello World", 6));
	printf("%s\n", dest);
	return (0);
}
