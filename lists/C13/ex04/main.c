#include "ft_btree.h"
#include "btree_util.h"

void	btree_insert_data(t_btree **root, void *item, int (*cmpf)(void *, void *));

static void	t(int n, char **items)
{
	t_btree	*r;
	int		i;

	r = NULL;
	printf("insere:");
	i = 0;
	while (i < n)
	{
		printf(" %s", items[i]);
		btree_insert_data(&r, items[i++], t_cmp);
	}
	printf(" -> ");
	t_print(r);
	printf("\n");
	t_free(r);
}

int	main(void)
{
	char	*a[] = {"m", "f", "t", "b", "h", "p", "z"};
	char	*b[] = {"a", "b", "c", "d"};
	char	*c[] = {"d", "c", "b", "a"};
	char	*d[] = {"m", "m", "f", "m", "f"};

	t(7, a);
	t(4, b);
	t(4, c);
	t(5, d);
	t(1, a);
	return (0);
}
