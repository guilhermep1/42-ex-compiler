#include <stdlib.h>

int	*ft_map(int *tab, int length, int (*f)(int))
{
	int	*r;
	int	i;

	r = malloc(sizeof(int) * length);
	if (!r)
		return (NULL);
	i = -1;
	while (++i < length)
		r[i] = f(tab[i]);
	return (r);
}
