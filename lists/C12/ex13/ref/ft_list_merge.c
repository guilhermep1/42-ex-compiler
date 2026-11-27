#include <stdlib.h>
#include "ft_list.h"

void	ft_list_merge(t_list **begin_list1, t_list *begin_list2)
{
	t_list	*l;

	if (!*begin_list1)
	{
		*begin_list1 = begin_list2;
		return ;
	}
	l = *begin_list1;
	while (l->next)
		l = l->next;
	l->next = begin_list2;
}
