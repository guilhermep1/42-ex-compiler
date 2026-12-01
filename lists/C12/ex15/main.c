#include <stdio.h>
#include <stdlib.h>
#include "ft_list.h"

void	ft_list_reverse_fun(t_list *begin_list);

t_list	*new(void *data)
{
	t_list	*elem;

	elem = malloc(sizeof(t_list));
	elem->data = data;
	elem->next = NULL;
	return (elem);
}

void	print_list(t_list *list)
{
	while (list)
	{
		printf("%s ", (char *)list->data);
		list = list->next;
	}
	printf("\n");
}

int	main(void)
{
	t_list	*list;

	list = new("a");
	list->next = new("b");
	list->next->next = new("c");
	list->next->next->next = new("d");
	ft_list_reverse_fun(list);
	print_list(list);
	return (0);
}
