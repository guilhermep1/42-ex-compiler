#include <stdio.h>
#include "ft_list.h"

t_list	*ft_list_push_strs(int size, char **strs);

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
	char	*strs[] = {"a", "b", "c"};

	list = ft_list_push_strs(3, strs);
	print_list(list);
	return (0);
}
