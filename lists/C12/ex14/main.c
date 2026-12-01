#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ft_list.h"

void	ft_list_sort(t_list **begin_list, int (*cmp)());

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

int	main(void)
{
	t_list	*list;

	list = new("c");
	list->next = new("a");
	list->next->next = new("b");
	ft_list_sort(&list, &cmp);
	print_list(list);
	return (0);
}
