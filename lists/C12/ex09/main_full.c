#include "ft_list.h"
#include "list_util.h"

void	ft_list_foreach(t_list *begin_list, void (*f)(void *));

static void	show(void *data)
{
	printf("[%s]", (char *)data);
}

int	main(void)
{
	char	*s[] = {"um", "dois", "tres"};
	t_list	*l;

	l = l_make(3, s);
	ft_list_foreach(l, show);
	printf("\n");
	ft_list_foreach(NULL, show);
	printf("lista vazia: ok\n");
	l_free(l);
	return (0);
}
