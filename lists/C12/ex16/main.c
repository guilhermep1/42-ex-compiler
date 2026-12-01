#include <stdio.h>
#include <string.h>
#include "ft_list.h"

void	ft_sorted_list_insert(t_list **begin_list, void *data, int (*cmp)());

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

	list = NULL;
	ft_sorted_list_insert(&list, "c", &cmp);
	ft_sorted_list_insert(&list, "a", &cmp);
	ft_sorted_list_insert(&list, "d", &cmp);
	ft_sorted_list_insert(&list, "b", &cmp);
	print_list(list);
	return (0);
}
