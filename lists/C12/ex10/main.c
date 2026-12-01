#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ft_list.h"

void	ft_list_foreach_if(t_list *begin_list, void (*f)(void *),
		void *data_ref, int (*cmp)());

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

void	print(void *data)
{
	printf("%s\n", (char *)data);
}

int	main(void)
{
	t_list	*list;

	list = new("a");
	list->next = new("b");
	list->next->next = new("a");
	ft_list_foreach_if(list, &print, "a", &cmp);
	return (0);
}
