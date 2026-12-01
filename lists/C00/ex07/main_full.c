#include <unistd.h>
#include <limits.h>

void	ft_putnbr(int nb);

static void	t(int n)
{
	ft_putnbr(n);
	write(1, "\n", 1);
}

int	main(void)
{
	t(0);
	t(5);
	t(-5);
	t(9);
	t(10);
	t(-10);
	t(42);
	t(-42);
	t(100);
	t(123456789);
	t(-987654321);
	t(INT_MAX);
	t(INT_MIN);
	t(INT_MIN + 1);
	return (0);
}
