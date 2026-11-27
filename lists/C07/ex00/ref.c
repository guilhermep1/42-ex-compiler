#include <stdlib.h>

char	*ft_strdup(char *src)
{
	int		len;
	char	*d;

	len = 0;
	while (src[len])
		len++;
	d = malloc(len + 1);
	if (!d)
		return (NULL);
	len = -1;
	while (src[++len])
		d[len] = src[len];
	d[len] = '\0';
	return (d);
}
