int	ft_str_is_printable(char *str)
{
	int	c;

	while (*str)
	{
		c = (unsigned char)*str;
		if (!(c >= 32 && c <= 126))
			return (0);
		str++;
	}
	return (1);
}
