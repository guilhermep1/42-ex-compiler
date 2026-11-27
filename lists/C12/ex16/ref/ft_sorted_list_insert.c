#include <stdlib.h>
#include "ft_list.h"

void	ft_sorted_list_insert(t_list **begin_list, void *data, int (*cmp)())
{
	t_list	*e;

	e = ft_create_elem(data);
	if (!e)
		return ;
	while (*begin_list && (*cmp)((*begin_list)->data, data) <= 0)
		begin_list = &(*begin_list)->next;
	e->next = *begin_list;
	*begin_list = e;
}
