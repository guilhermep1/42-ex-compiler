#include "ft_list.h"
#include "list_util.h"

void	ft_list_push_front(t_list **begin_list, void *data);

int	main(void)
{
	t_list	*l;

	l = NULL;
	ft_list_push_front(&l, "a");
	l_print(l);
	printf("\n");
	ft_list_push_front(&l, "b");
	ft_list_push_front(&l, "c");
	l_print(l);
	printf("\n");
	l_free(l);
	return (0);
}
