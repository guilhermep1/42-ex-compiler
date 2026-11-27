#include <stdlib.h>

int	*ft_range(int min, int max)
{
	int	*r;
	int	i;

	if (min >= max)
		return (NULL);
	r = malloc(sizeof(int) * (long)(max - min));
	if (!r)
		return (NULL);
	i = 0;
	while (min < max)
		r[i++] = min++;
	return (r);
}
