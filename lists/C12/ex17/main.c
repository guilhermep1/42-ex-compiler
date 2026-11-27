#include "ft_list.h"
#include "list_util.h"

void	ft_sorted_list_merge(t_list **begin_list1, t_list *begin_list2, int (*cmp)());

static void	t(int n1, char **s1, int n2, char **s2)
{
	t_list	*a;
	t_list	*b;

	a = l_make(n1, s1);
	b = l_make(n2, s2);
	l_print(a);
	printf(" + ");
	l_print(b);
	ft_sorted_list_merge(&a, b, l_cmp);
	printf(" -> ");
	l_print(a);
	printf("\n");
	l_free(a);
}

int	main(void)
{
	char	*x[] = {"a", "c", "e", "g"};
	char	*y[] = {"b", "d", "f", "h", "i"};
	char	*z[] = {"0", "z"};

	t(4, x, 5, y);
	t(5, y, 4, x);
	t(4, x, 2, z);
	t(0, x, 3, y);
	t(3, x, 0, y);
	t(0, x, 0, y);
	t(2, x, 2, x);
	return (0);
}
