#include <stdio.h>
#include <stdlib.h>
#include "ft_list.h"

void	ft_list_clear(t_list *begin_list, void (*free_fct)(void *));

t_list	*new(void *data)
{
	t_list	*elem;

	elem = malloc(sizeof(t_list));
	elem->data = data;
	elem->next = NULL;
	return (elem);
}

void	del(void *data)
{
	printf("free %s\n", (char *)data);
}

int	main(void)
{
	t_list	*list;

	list = new("a");
	list->next = new("b");
	list->next->next = new("c");
	ft_list_clear(list, &del);
	return (0);
}
