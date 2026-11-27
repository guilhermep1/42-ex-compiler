#include "ft_list.h"
#include "list_util.h"

t_list	*ft_create_elem(void *data);

int	main(void)
{
	t_list	*e;
	char	*s;
	int		n;

	s = "Hello";
	e = ft_create_elem(s);
	if (!e)
		return (printf("NULL\n"), 0);
	printf("data == argumento: %s\n", e->data == s ? "sim" : "NAO");
	printf("next == NULL: %s\n", e->next == NULL ? "sim" : "NAO");
	free(e);
	n = 42;
	e = ft_create_elem(&n);
	printf("data (int) = %d\n", *(int *)e->data);
	free(e);
	e = ft_create_elem(NULL);
	printf("data NULL: %s, next NULL: %s\n", e->data == NULL ? "sim" : "NAO",
		e->next == NULL ? "sim" : "NAO");
	free(e);
	return (0);
}
