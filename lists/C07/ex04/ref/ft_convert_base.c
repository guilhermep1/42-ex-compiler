#include <stdlib.h>

int	base_len(char *base);
int	base_idx(char c, char *base);
int	is_space(char c);

static char	*itoa_base(long n, char *base, int len)
{
	char	buf[40];
	int		i;
	int		neg;
	char	*r;

	neg = n < 0;
	if (neg)
		n = -n;
	i = 39;
	buf[i] = '\0';
	if (n == 0)
		buf[--i] = base[0];
	while (n > 0)
	{
		buf[--i] = base[n % len];
		n /= len;
	}
	if (neg)
		buf[--i] = '-';
	r = malloc(40 - i);
	if (!r)
		return (NULL);
	neg = 0;
	while (i <= 39)
		r[neg++] = buf[i++];
	return (r);
}

char	*ft_convert_base(char *nbr, char *base_from, char *base_to)
{
	int		lf;
	int		lt;
	int		sign;
	long	res;

	lf = base_len(base_from);
	lt = base_len(base_to);
	if (!lf || !lt)
		return (NULL);
	while (is_space(*nbr))
		nbr++;
	sign = 1;
	while (*nbr == '+' || *nbr == '-')
		if (*nbr++ == '-')
			sign = -sign;
	res = 0;
	while (base_idx(*nbr, base_from) >= 0)
		res = res * lf + base_idx(*nbr++, base_from);
	return (itoa_base(res * sign, base_to, lt));
}
