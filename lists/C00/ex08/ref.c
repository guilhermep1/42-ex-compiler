#include <unistd.h>

static void	rec(char *buf, int pos, int n, char start)
{
	char	c;

	if (pos == n)
	{
		write(1, buf, n);
		if (buf[0] != '0' + 10 - n)
			write(1, ", ", 2);
		return ;
	}
	c = start;
	while (c <= '9')
	{
		buf[pos] = c;
		rec(buf, pos + 1, n, c + 1);
		c++;
	}
}

void	ft_print_combn(int n)
{
	char	buf[10];

	if (n <= 0 || n >= 10)
		return ;
	rec(buf, 0, n, '0');
}
