#include <stdio.h>

char	*ft_strjoin(int size, char **strs, char *sep);

int	main(void)
{
	char	*strs[] = {"Hello", "World", "42"};

	printf("%s\n", ft_strjoin(3, strs, ", "));
	printf("[%s]\n", ft_strjoin(0, strs, ", "));
	return (0);
}
