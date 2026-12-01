#include "ft_list.h"
#include "list_util.h"

int	ft_list_size(t_list *begin_list);

int	main(void)
{
	char	*s[] = {"a", "b", "c", "d", "e"};
	t_list	*l;

	printf("vazia: %d\n", ft_list_size(NULL));
	l = l_make(1, s);
	printf("1 elemento: %d\n", ft_list_size(l));
	l_free(l);
	l = l_make(5, s);
	printf("5 elementos: %d\n", ft_list_size(l));
	l_free(l);
	return (0);
}
