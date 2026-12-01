#include "ft_list.h"
#include "list_util.h"

void	ft_sorted_list_insert(t_list **begin_list, void *data, int (*cmp)());

static void	t(int n, char **s, char *data)
{
	t_list	*l;

	l = l_make(n, s);
	l_print(l);
	printf(" insere \"%s\" -> ", data);
	ft_sorted_list_insert(&l, data, l_cmp);
	l_print(l);
	printf("\n");
	l_free(l);
}

int	main(void)
{
	char	*s[] = {"b", "d", "f"};

	t(3, s, "a");
	t(3, s, "c");
	t(3, s, "e");
	t(3, s, "g");
	t(3, s, "d");
	t(0, s, "x");
	t(1, s, "a");
	return (0);
}
