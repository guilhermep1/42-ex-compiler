int	ft_str_is_numeric(char *str)
{
	int	c;

	while (*str)
	{
		c = (unsigned char)*str;
		if (!(c >= '0' && c <= '9'))
			return (0);
		str++;
	}
	return (1);
}
