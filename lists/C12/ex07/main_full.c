#include "ft_list.h"
#include "list_util.h"

t_list	*ft_list_at(t_list *begin_list, unsigned int nbr);

int	main(void)
{
	char			*s[] = {"zero", "um", "dois", "tres"};
	t_list			*l;
	t_list			*r;
	unsigned int	i;

	l = l_make(4, s);
	i = 0;
	while (i < 6)
	{
		r = ft_list_at(l, i);
		printf("ft_list_at(%u) -> %s\n", i, r ? (char *)r->data : "NULL");
		i++;
	}
	r = ft_list_at(l, 4294967295u);
	printf("ft_list_at(UINT_MAX) -> %s\n", r ? (char *)r->data : "NULL");
	r = ft_list_at(NULL, 0);
	printf("lista vazia -> %s\n", r ? "NAO NULL" : "NULL");
	l_free(l);
	return (0);
}
