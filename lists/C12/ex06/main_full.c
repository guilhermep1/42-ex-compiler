#include "ft_list.h"
#include "list_util.h"

void	ft_list_clear(t_list *begin_list, void (*free_fct)(void *));

static void	my_free(void *data)
{
	printf("free_fct(\"%s\") ", (char *)data);
	free(data);
}

int	main(void)
{
	char	*s[] = {"um", "dois", "tres"};
	t_list	*l;
	int		i;

	l = NULL;
	i = 3;
	while (i-- > 0)
	{
		t_list *e = l_new(strdup(s[i]));
		e->next = l;
		l = e;
	}
	ft_list_clear(l, my_free);
	printf("\n");
	ft_list_clear(NULL, my_free);
	printf("lista vazia: ok\n");
	return (0);
}
