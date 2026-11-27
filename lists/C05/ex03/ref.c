int	ft_recursive_power(int nb, int power)
{
	int	r;

	if (power < 0)
		return (0);
	r = 1;
	while (power-- > 0)
		r *= nb;
	return (r);
}
