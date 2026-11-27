#include <stdlib.h>
#include "ft_list.h"

t_list	*ft_list_push_strs(int size, char **strs)
{
	t_list	*head;
	t_list	*e;
	int		i;

	head = NULL;
	i = 0;
	while (i < size)
	{
		e = ft_create_elem(strs[i++]);
		if (!e)
			return (head);
		e->next = head;
		head = e;
	}
	return (head);
}
