#include <stdlib.h>
#include "ft_list.h"

void	ft_list_push_back(t_list **begin_list, void *data)
{
	t_list	*l;

	if (!*begin_list)
	{
		*begin_list = ft_create_elem(data);
		return ;
	}
	l = *begin_list;
	while (l->next)
		l = l->next;
	l->next = ft_create_elem(data);
}
