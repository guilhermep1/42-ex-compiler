#include <stdlib.h>
#include "ft_list.h"

void	ft_list_reverse_fun(t_list *begin_list)
{
	t_list	*a;
	t_list	*b;
	void	*t;
	int		n;
	int		i;

	n = 0;
	a = begin_list;
	while (a && ++n)
		a = a->next;
	while (n > 1)
	{
		b = begin_list;
		i = 0;
		while (++i < n)
			b = b->next;
		t = begin_list->data;
		begin_list->data = b->data;
		b->data = t;
		begin_list = begin_list->next;
		n -= 2;
	}
}
