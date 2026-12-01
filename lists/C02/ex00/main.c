#include <stdio.h>

char	*ft_strcpy(char *dest, char *src);

int	main(void)
{
	char	dest[20];

	printf("%s\n", ft_strcpy(dest, "Hello World"));
	printf("%s\n", ft_strcpy(dest, ""));
	return (0);
}
