#include <stdlib.h>
#include "ft_list.h"

__attribute__((weak))
t_list	*ft_create_elem(void *data)
{
	t_list	*e;

	e = malloc(sizeof(t_list));
	if (!e)
		return (NULL);
	e->data = data;
	e->next = NULL;
	return (e);
}
