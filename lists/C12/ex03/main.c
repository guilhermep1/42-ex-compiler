#include "ft_list.h"
#include "list_util.h"

t_list	*ft_list_last(t_list *begin_list);

int	main(void)
{
	char	*s[] = {"a", "b", "c", "d", "e"};
	t_list	*l;
	t_list	*r;

	printf("vazia: %s\n", ft_list_last(NULL) == NULL ? "NULL" : "NAO NULL");
	l = l_make(1, s);
	r = ft_list_last(l);
	printf("1 elemento: %s\n", r == l ? "o proprio elemento" : "ERRADO");
	l_free(l);
	l = l_make(5, s);
	r = ft_list_last(l);
	printf("5 elementos: %s (next NULL: %s)\n", r ? (char *)r->data : "NULL",
		r && !r->next ? "sim" : "NAO");
	l_free(l);
	return (0);
}
