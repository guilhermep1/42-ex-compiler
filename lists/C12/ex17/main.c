#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ft_list.h"

void	ft_sorted_list_merge(t_list **begin_list1, t_list *begin_list2,
		int (*cmp)());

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
	t_list	*list2;

	list = new("a");
	list->next = new("c");
	list->next->next = new("e");
	list2 = new("b");
	list2->next = new("d");
	ft_sorted_list_merge(&list, list2, &cmp);
	print_list(list);
	return (0);
}
