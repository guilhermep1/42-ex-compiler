int	ft_str_is_alpha(char *str)
{
	int	c;

	while (*str)
	{
		c = (unsigned char)*str;
		if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')))
			return (0);
		str++;
	}
	return (1);
}
