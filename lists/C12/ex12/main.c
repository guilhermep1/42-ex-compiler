#include "ft_list.h"
#include "list_util.h"

void	ft_list_remove_if(t_list **begin_list, void *data_ref, int (*cmp)(), void (*free_fct)(void *));

static void	my_free(void *data)
{
	printf("free_fct(\"%s\") ", (char *)data);
	free(data);
}

static void	t(int n, char **s, char *ref)
{
	t_list	*l;
	t_list	**p;
	int		i;

	l = NULL;
	p = &l;
	i = 0;
	while (i < n)
	{
		*p = l_new(strdup(s[i++]));
		p = &(*p)->next;
	}
	l_print(l);
	printf(" remove \"%s\": ", ref);
	ft_list_remove_if(&l, ref, l_cmp, my_free);
	printf("-> ");
	l_print(l);
	printf("\n");
	while (l)
	{
		t_list *nx = l->next;
		free(l->data);
		free(l);
		l = nx;
	}
}

int	main(void)
{
	char	*a[] = {"x", "a", "x", "b", "x"};
	char	*b[] = {"x", "x", "x"};
	char	*c[] = {"a", "b"};

	t(5, a, "x");
	t(5, a, "a");
	t(3, b, "x");
	t(2, c, "z");
	t(0, c, "a");
	return (0);
}
