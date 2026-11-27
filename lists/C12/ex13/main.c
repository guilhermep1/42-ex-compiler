#include "ft_list.h"
#include "list_util.h"

void	ft_list_merge(t_list **begin_list1, t_list *begin_list2);

static void	t(int n1, char **s1, int n2, char **s2)
{
	t_list	*a;
	t_list	*b;

	a = l_make(n1, s1);
	b = l_make(n2, s2);
	l_print(a);
	printf(" + ");
	l_print(b);
	ft_list_merge(&a, b);
	printf(" -> ");
	l_print(a);
	printf("\n");
	l_free(a);
}

int	main(void)
{
	char	*x[] = {"a", "b", "c"};
	char	*y[] = {"d", "e"};

	t(3, x, 2, y);
	t(0, x, 2, y);
	t(3, x, 0, y);
	t(1, x, 1, y);
	t(0, x, 0, y);
	return (0);
}
