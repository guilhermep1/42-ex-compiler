#include <stdio.h>
#include "ft_list.h"

void	ft_list_push_back(t_list **begin_list, void *data);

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

	list = NULL;
	ft_list_push_back(&list, "a");
	ft_list_push_back(&list, "b");
	ft_list_push_back(&list, "c");
	print_list(list);
	return (0);
}
