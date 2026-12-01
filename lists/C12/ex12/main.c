#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ft_list.h"

void	ft_list_remove_if(t_list **begin_list, void *data_ref,
		int (*cmp)(), void (*free_fct)(void *));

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

int	cmp(void *a, void *b)
{
	return (strcmp(a, b));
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
	list->next->next = new("a");
	ft_list_remove_if(&list, "a", &cmp, &del);
	print_list(list);
	return (0);
}
