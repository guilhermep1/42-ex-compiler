#include <stdio.h>
#include <stdlib.h>
#include "ft_list.h"

t_list	*ft_list_at(t_list *begin_list, unsigned int nbr);

t_list	*new(void *data)
{
	t_list	*elem;

	elem = malloc(sizeof(t_list));
	elem->data = data;
	elem->next = NULL;
	return (elem);
}

int	main(void)
{
	t_list	*list;

	list = new("a");
	list->next = new("b");
	list->next->next = new("c");
	printf("%s\n", (char *)ft_list_at(list, 0)->data);
	printf("%s\n", (char *)ft_list_at(list, 2)->data);
	printf("%d\n", ft_list_at(list, 5) == NULL);
	return (0);
}
