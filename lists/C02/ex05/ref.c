int	ft_str_is_uppercase(char *str)
{
	int	c;

	while (*str)
	{
		c = (unsigned char)*str;
		if (!(c >= 'A' && c <= 'Z'))
			return (0);
		str++;
	}
	return (1);
}
