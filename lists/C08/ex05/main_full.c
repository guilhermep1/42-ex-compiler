#include "tlib.h"
#include "ft_stock_str.h"

static void	t(int ac, char **av)
{
	t_stock_str	*tab;
	int			i;

	printf("--- ac=%d\n", ac);
	tab = ft_strs_to_tab(ac, av);
	if (!tab)
	{
		printf("NULL\n");
		return ;
	}
	i = 0;
	while (i < ac)
	{
		if (tab[i].str != av[i])
			printf("[str do elemento %d nao aponta para av[%d]]\n", i, i);
		if (tab[i].copy == av[i])
			printf("[copy do elemento %d nao e uma copia nova]\n", i);
		i++;
	}
	if (ac > 0 && tab[0].copy && tab[0].copy != av[0] && tab[0].copy[0])
		tab[0].copy[0] = '*';
	ft_show_tab(tab);
	i = 0;
	while (i < ac)
		free(tab[i++].copy);
	free(tab);
}

int	main(void)
{
	char	*a[] = {"Hello", "World", "42", "", "Sao Paulo"};
	char	*b[] = {"sozinho"};

	t(5, a);
	t(1, b);
	t(0, a);
	return (0);
}
