#include <stdlib.h>

static int	is_sep(char c, char *set)
{
	while (*set)
		if (c == *set++)
			return (1);
	return (0);
}

static int	count(char *s, char *set)
{
	int	n;

	n = 0;
	while (*s)
	{
		while (*s && is_sep(*s, set))
			s++;
		if (*s)
			n++;
		while (*s && !is_sep(*s, set))
			s++;
	}
	return (n);
}

char	**ft_split(char *str, char *charset)
{
	char	**r;
	int		i;
	int		len;
	int		k;

	r = malloc(sizeof(char *) * (count(str, charset) + 1));
	if (!r)
		return (NULL);
	i = 0;
	while (*str)
	{
		while (*str && is_sep(*str, charset))
			str++;
		len = 0;
		while (str[len] && !is_sep(str[len], charset))
			len++;
		if (len == 0)
			break ;
		r[i] = malloc(len + 1);
		k = -1;
		while (++k < len)
			r[i][k] = str[k];
		r[i++][k] = '\0';
		str += len;
	}
	r[i] = NULL;
	return (r);
}
