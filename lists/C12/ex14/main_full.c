#include "ft_list.h"
#include "list_util.h"

void	ft_list_sort(t_list **begin_list, int (*cmp)());

static void	t(int n, char **s)
{
	t_list	*l;

	l = l_make(n, s);
	l_print(l);
	ft_list_sort(&l, l_cmp);
	printf(" -> ");
	l_print(l);
	printf("\n");
	l_free(l);
}

int	main(void)
{
	char	*a[] = {"d", "b", "e", "a", "c"};
	char	*b[] = {"a", "b", "c"};
	char	*c[] = {"c", "b", "a"};
	char	*d[] = {"b", "a", "b", "a"};
	char	*e[] = {"banana", "Banana", "apple", "", "42"};

	t(5, a);
	t(3, b);
	t(3, c);
	t(4, d);
	t(5, e);
	t(1, a);
	t(0, a);
	return (0);
}
