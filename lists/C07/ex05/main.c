#include <stdio.h>

char	**ft_split(char *str, char *charset);

int	main(void)
{
	char	**tab;
	int		i;

	tab = ft_split("  Hello,World  42,,", " ,");
	i = 0;
	while (tab[i])
		printf("[%s]\n", tab[i++]);
	return (0);
}
