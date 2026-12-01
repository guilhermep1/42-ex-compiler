#include <stdio.h>

int	ft_count_if(char **tab, int length, int (*f)(char *));

int	starts_with_a(char *str)
{
	return (str[0] == 'a');
}

int	main(void)
{
	char	*tab[] = {"abacate", "banana", "amora", "uva", "acerola"};

	printf("%d\n", ft_count_if(tab, 5, &starts_with_a));
	printf("%d\n", ft_count_if(tab, 2, &starts_with_a));
	return (0);
}
