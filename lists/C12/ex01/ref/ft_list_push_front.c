#include <stdlib.h>
#include "ft_list.h"

void	ft_list_push_front(t_list **begin_list, void *data)
{
	t_list	*e;

	e = ft_create_elem(data);
	if (!e)
		return ;
	e->next = *begin_list;
	*begin_list = e;
}
