/* Helpers das mains da C12 (não usam as funções do aluno). */
#ifndef LIST_UTIL_H
# define LIST_UTIL_H
# include "tlib.h"

static inline t_list	*l_new(void *data)
{
	t_list	*e;

	e = malloc(sizeof(t_list));
	e->data = data;
	e->next = NULL;
	return (e);
}

/* lista na mesma ordem do array */
static inline t_list	*l_make(int n, char **strs)
{
	t_list	*head;
	t_list	**p;
	int		i;

	head = NULL;
	p = &head;
	i = 0;
	while (i < n)
	{
		*p = l_new(strs[i++]);
		p = &(*p)->next;
	}
	return (head);
}

static inline void	l_print(t_list *l)
{
	int	guard;

	guard = 0;
	printf("{");
	while (l && guard++ < 100)
	{
		t_str((char *)l->data);
		if (l->next)
			printf(" -> ");
		l = l->next;
	}
	if (l)
		printf(" ... (loop infinito na lista!)");
	printf("}");
}

static inline void	l_free(t_list *l)
{
	t_list	*n;
	int		guard;

	guard = 0;
	while (l && guard++ < 100)
	{
		n = l->next;
		free(l);
		l = n;
	}
}

static inline int	l_cmp(void *a, void *b)
{
	return (strcmp((char *)a, (char *)b));
}
#endif
