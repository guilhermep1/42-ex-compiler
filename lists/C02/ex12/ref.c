#include <unistd.h>

static void	put_hex(unsigned long n, int digits)
{
	char	*hex;
	char	buf[16];
	int		i;

	hex = "0123456789abcdef";
	i = digits;
	while (i-- > 0)
	{
		buf[i] = hex[n % 16];
		n /= 16;
	}
	write(1, buf, digits);
}

static void	print_line(unsigned char *p, unsigned int n)
{
	unsigned int	i;

	put_hex((unsigned long)p, 16);
	write(1, ": ", 2);
	i = 0;
	while (i < 16)
	{
		if (i < n)
			put_hex(p[i], 2);
		else
			write(1, "  ", 2);
		if (i % 2 == 1)
			write(1, " ", 1);
		i++;
	}
	i = 0;
	while (i < n)
	{
		if (p[i] >= 32 && p[i] <= 126)
			write(1, &p[i], 1);
		else
			write(1, ".", 1);
		i++;
	}
	write(1, "\n", 1);
}

void	*ft_print_memory(void *addr, unsigned int size)
{
	unsigned int	i;
	unsigned int	n;

	i = 0;
	while (i < size)
	{
		n = size - i;
		if (n > 16)
			n = 16;
		print_line((unsigned char *)addr + i, n);
		i += 16;
	}
	return (addr);
}
