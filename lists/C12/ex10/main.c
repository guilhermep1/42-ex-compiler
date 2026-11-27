#include "ft_list.h"
#include "list_util.h"

void	ft_list_foreach_if(t_list *begin_list, void (*f)(void *), void *data_ref, int (*cmp)());

static void	show(void *data)
{
	printf("[%s]", (char *)data);
}

int	main(void)
{
	char	*s[] = {"a", "b", "a", "c", "a"};
	t_list	*l;

	l = l_make(5, s);
	printf("cmp == \"a\": ");
	ft_list_foreach_if(l, show, "a", l_cmp);
	printf("\ncmp == \"c\": ");
	ft_list_foreach_if(l, show, "c", l_cmp);
	printf("\ncmp == \"z\": ");
	ft_list_foreach_if(l, show, "z", l_cmp);
	printf("\nlista vazia: ");
	ft_list_foreach_if(NULL, show, "a", l_cmp);
	printf("ok\n");
	l_free(l);
	return (0);
}
