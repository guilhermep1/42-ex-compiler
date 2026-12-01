#include <unistd.h>

void	ft_is_negative(int n);

int	main(void)
{
	ft_is_negative(-42);
	ft_is_negative(0);
	ft_is_negative(42);
	write(1, "\n", 1);
	return (0);
}
