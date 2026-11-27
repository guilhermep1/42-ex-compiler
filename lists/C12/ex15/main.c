#include "ft_list.h"
#include "list_util.h"

void	ft_list_reverse_fun(t_list *begin_list);

static void	t(int n, char **s)
{
	t_list	*l;

	l = l_make(n, s);
	l_print(l);
	ft_list_reverse_fun(l);
	printf(" -> ");
	l_print(l);
	printf("\n");
	l_free(l);
}

int	main(void)
{
	char	*s[] = {"a", "b", "c", "d", "e"};

	t(5, s);
	t(4, s);
	t(2, s);
	t(1, s);
	t(0, s);
	return (0);
}
