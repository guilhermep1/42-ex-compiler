#include <unistd.h>

void	ft_print_combn(int n);

int	main(void)
{
	int		n;

	n = 1;
	while (n <= 9)
	{
		ft_print_combn(n);
		write(1, "\n", 1);
		n++;
	}
	return (0);
}
