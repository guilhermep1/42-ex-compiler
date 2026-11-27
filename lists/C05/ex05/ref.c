int	ft_sqrt(int nb)
{
	long	i;

	i = 0;
	while (i * i < nb)
		i++;
	if (i * i == nb)
		return ((int)i);
	return (0);
}
