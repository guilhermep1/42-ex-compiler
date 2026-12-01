#include <stdio.h>

char	*ft_strcat(char *dest, char *src);

int	main(void)
{
	char	dest[50] = "Hello ";

	printf("%s\n", ft_strcat(dest, "World"));
	printf("%s\n", ft_strcat(dest, ""));
	return (0);
}
