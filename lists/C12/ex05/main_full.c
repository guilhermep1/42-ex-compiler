#include "ft_list.h"
#include "list_util.h"

t_list	*ft_list_push_strs(int size, char **strs);

int	main(void)
{
	char	*s[] = {"primeiro", "segundo", "terceiro", "quarto"};
	t_list	*l;

	l = ft_list_push_strs(4, s);
	l_print(l);
	printf("\n");
	printf("data aponta para a string original: %s\n",
		l && l->data == s[3] ? "sim" : "NAO");
	l_free(l);
	l = ft_list_push_strs(1, s);
	l_print(l);
	printf("\n");
	l_free(l);
	l = ft_list_push_strs(0, s);
	printf("size 0: %s\n", l == NULL ? "NULL" : "NAO NULL");
	return (0);
}
