#include <stdlib.h>
#include "ft_stock_str.h"

static char	*dup(char *s, int *len)
{
	char	*d;
	int		i;

	*len = 0;
	while (s[*len])
		(*len)++;
	d = malloc(*len + 1);
	if (!d)
		return (NULL);
	i = -1;
	while (++i <= *len)
		d[i] = s[i];
	return (d);
}

__attribute__((weak))
struct s_stock_str	*ft_strs_to_tab(int ac, char **av)
{
	t_stock_str	*t;
	int			i;

	t = malloc(sizeof(t_stock_str) * (ac + 1));
	if (!t)
		return (NULL);
	i = 0;
	while (i < ac)
	{
		t[i].str = av[i];
		t[i].copy = dup(av[i], &t[i].size);
		if (!t[i].copy)
			return (NULL);
		i++;
	}
	t[i].size = 0;
	t[i].str = 0;
	t[i].copy = 0;
	return (t);
}
