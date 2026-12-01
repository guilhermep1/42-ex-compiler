#include <stdio.h>

char	*ft_strupcase(char *str);

int	main(void)
{
	char	str[] = "Hello World 42!";

	printf("%s\n", ft_strupcase(str));
	return (0);
}
