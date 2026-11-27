#include "ft_list.h"
#include "list_util.h"

t_list	*ft_list_find(t_list *begin_list, void *data_ref, int (*cmp)());

static int	index_of(t_list *l, t_list *e)
{
	int	i;

	i = 0;
	while (l)
	{
		if (l == e)
			return (i);
		l = l->next;
		i++;
	}
	return (-1);
}

int	main(void)
{
	char	*s[] = {"a", "b", "c", "b"};
	char	*f[] = {"a", "b", "c", "z"};
	t_list	*l;
	t_list	*r;
	int		i;

	l = l_make(4, s);
	i = 0;
	while (i < 4)
	{
		r = ft_list_find(l, f[i], l_cmp);
		printf("procura \"%s\" -> elemento %d\n", f[i], index_of(l, r));
		i++;
	}
	printf("lista vazia -> %s\n", ft_list_find(NULL, "a", l_cmp) ? "NAO NULL" : "NULL");
	l_free(l);
	return (0);
}
