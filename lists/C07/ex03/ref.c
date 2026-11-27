#include <stdlib.h>

static int	len(char *s)
{
	int	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

static char	*cpy(char *dst, char *src)
{
	while (*src)
		*dst++ = *src++;
	return (dst);
}

char	*ft_strjoin(int size, char **strs, char *sep)
{
	int		total;
	int		i;
	char	*r;
	char	*p;

	total = 0;
	i = 0;
	while (i < size)
		total += len(strs[i++]);
	if (size > 0)
		total += len(sep) * (size - 1);
	r = malloc(total + 1);
	if (!r)
		return (NULL);
	p = r;
	i = 0;
	while (i < size)
	{
		p = cpy(p, strs[i]);
		if (i < size - 1)
			p = cpy(p, sep);
		i++;
	}
	*p = '\0';
	return (r);
}
