#include <stdio.h>

void	ft_sort_string_tab(char **tab);

int	main(void)
{
	char	*tab[] = {"banana", "apple", "Cherry", "42", "apple", NULL};
	int		i;

	ft_sort_string_tab(tab);
	i = 0;
	while (tab[i])
		printf("%s\n", tab[i++]);
	return (0);
}
