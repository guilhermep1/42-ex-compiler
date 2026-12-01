#include <stdio.h>
#include <string.h>

void	ft_advanced_sort_string_tab(char **tab, int (*cmp)(char *, char *));

int	reverse(char *a, char *b)
{
	return (strcmp(b, a));
}

int	main(void)
{
	char	*tab[] = {"banana", "apple", "Cherry", "42", NULL};
	int		i;

	ft_advanced_sort_string_tab(tab, &reverse);
	i = 0;
	while (tab[i])
		printf("%s\n", tab[i++]);
	return (0);
}
