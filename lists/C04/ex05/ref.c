static int	is_space(char c)
{
	return (c == ' ' || (c >= 9 && c <= 13));
}

static int	base_len(char *base)
{
	int	i;
	int	j;

	i = 0;
	while (base[i])
	{
		if (base[i] == '+' || base[i] == '-' || is_space(base[i]))
			return (0);
		j = i + 1;
		while (base[j])
			if (base[i] == base[j++])
				return (0);
		i++;
	}
	if (i < 2)
		return (0);
	return (i);
}

static int	idx(char c, char *base)
{
	int	i;

	i = 0;
	while (base[i])
	{
		if (base[i] == c)
			return (i);
		i++;
	}
	return (-1);
}

int	ft_atoi_base(char *str, char *base)
{
	int		len;
	int		sign;
	long	res;

	len = base_len(base);
	if (!len)
		return (0);
	while (is_space(*str))
		str++;
	sign = 1;
	while (*str == '+' || *str == '-')
		if (*str++ == '-')
			sign = -sign;
	res = 0;
	while (idx(*str, base) >= 0)
		res = res * len + idx(*str++, base);
	return ((int)(res * sign));
}
