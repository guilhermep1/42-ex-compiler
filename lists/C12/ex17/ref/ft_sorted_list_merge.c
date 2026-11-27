#include <stdlib.h>
#include "ft_list.h"

void	ft_sorted_list_merge(t_list **begin_list1, t_list *begin_list2,
		int (*cmp)())
{
	t_list	*next;
	t_list	**p;

	while (begin_list2)
	{
		next = begin_list2->next;
		p = begin_list1;
		while (*p && (*cmp)((*p)->data, begin_list2->data) <= 0)
			p = &(*p)->next;
		begin_list2->next = *p;
		*p = begin_list2;
		begin_list2 = next;
	}
}
