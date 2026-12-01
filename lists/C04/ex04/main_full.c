#include "tlib.h"

void	ft_putnbr_base(int nbr, char *base);

static void	t(int n, char *base)
{
	printf("%d em ", n);
	t_str(base);
	printf(" -> [");
	ft_putnbr_base(n, base);
	printf("]\n");
}

int	main(void)
{
	t(42, "0123456789");
	t(42, "01");
	t(42, "0123456789ABCDEF");
	t(42, "poneyvif");
	t(255, "0123456789abcdef");
	t(0, "0123456789");
	t(0, "01");
	t(-42, "0123456789");
	t(-255, "0123456789ABCDEF");
	t(INT_MAX, "0123456789");
	t(INT_MIN, "0123456789");
	t(INT_MIN, "01");
	t(INT_MIN, "0123456789ABCDEF");
	t(7, "ab");
	printf("-- bases invalidas (nao deve imprimir nada) --\n");
	t(42, "");
	t(42, "0");
	t(42, "0123456789012");
	t(42, "aa");
	t(42, "01+");
	t(42, "-01");
	return (0);
}
