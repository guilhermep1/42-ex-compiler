#include <stdio.h>

char	*ft_strncpy(char *dest, char *src, unsigned int n);

int	main(void)
{
	char	dest[10] = "XXXXXXXXX";

	printf("%s\n", ft_strncpy(dest, "abc", 2));
	printf("%s\n", ft_strncpy(dest, "abc", 5));
	return (0);
}
