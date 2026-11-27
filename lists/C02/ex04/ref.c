int	ft_str_is_lowercase(char *str)
{
	int	c;

	while (*str)
	{
		c = (unsigned char)*str;
		if (!(c >= 'a' && c <= 'z'))
			return (0);
		str++;
	}
	return (1);
}
