#include <stdio.h>

char	*ft_strlowcase(char *str);

int	main(void)
{
	char	str[] = "Hello World 42!";

	printf("%s\n", ft_strlowcase(str));
	return (0);
}
