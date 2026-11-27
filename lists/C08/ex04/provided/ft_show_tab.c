#include <unistd.h>
#include "ft_stock_str.h"

static void	putstr(char *s)
{
	while (*s)
		write(1, s++, 1);
	write(1, "\n", 1);
}

static void	putnbr(int n)
{
	char	c;

	if (n >= 10)
		putnbr(n / 10);
	c = n % 10 + '0';
	write(1, &c, 1);
}

__attribute__((weak))
void	ft_show_tab(struct s_stock_str *par)
{
	while (par->str)
	{
		putstr(par->str);
		putnbr(par->size);
		write(1, "\n", 1);
		putstr(par->copy);
		par++;
	}
}
