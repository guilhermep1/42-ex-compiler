#include <stdio.h>

char	*ft_strstr(char *str, char *to_find);

int	main(void)
{
	printf("%s\n", ft_strstr("Hello World", "World"));
	printf("%s\n", ft_strstr("Hello World", "o"));
	printf("%s\n", ft_strstr("Hello World", ""));
	printf("%d\n", ft_strstr("Hello World", "xyz") == NULL);
	return (0);
}
