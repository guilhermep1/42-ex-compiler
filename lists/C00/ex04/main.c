#include <unistd.h>
#include <limits.h>

void	ft_is_negative(int n);

static void	t(int n)
{
	ft_is_negative(n);
	write(1, "\n", 1);
}

int	main(void)
{
	t(-1);
	t(0);
	t(1);
	t(-42);
	t(42);
	t(INT_MAX);
	t(INT_MIN);
	return (0);
}
