#include <stdio.h>

int	ft_any(char **tab, int (*f)(char *));

int	starts_with_a(char *str)
{
	return (str[0] == 'a');
}

int	main(void)
{
	char	*tab1[] = {"banana", "abacaxi", "uva", NULL};
	char	*tab2[] = {"banana", "uva", NULL};

	printf("%d\n", ft_any(tab1, &starts_with_a));
	printf("%d\n", ft_any(tab2, &starts_with_a));
	return (0);
}
