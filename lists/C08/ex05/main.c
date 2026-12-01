#include "ft_stock_str.h"

int	main(void)
{
	char	*av[] = {"Hello", "World", "42"};

	ft_show_tab(ft_strs_to_tab(3, av));
	return (0);
}
