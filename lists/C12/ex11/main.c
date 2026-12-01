#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ft_list.h"

t_list	*ft_list_find(t_list *begin_list, void *data_ref, int (*cmp)());

t_list	*new(void *data)
{
	t_list	*elem;

	elem = malloc(sizeof(t_list));
	elem->data = data;
	elem->next = NULL;
	return (elem);
}

int	cmp(void *a, void *b)
{
	return (strcmp(a, b));
}

int	main(void)
{
	t_list	*list;

	list = new("a");
	list->next = new("b");
	list->next->next = new("c");
	printf("%s\n", (char *)ft_list_find(list, "b", &cmp)->data);
	printf("%d\n", ft_list_find(list, "z", &cmp) == NULL);
	return (0);
}
