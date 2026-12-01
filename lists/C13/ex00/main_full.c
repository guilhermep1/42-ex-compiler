#include "ft_btree.h"
#include "btree_util.h"

t_btree	*btree_create_node(void *item);

int	main(void)
{
	t_btree	*t;
	char	*s;

	s = "raiz";
	t = btree_create_node(s);
	if (!t)
		return (printf("NULL\n"), 0);
	printf("item == argumento: %s\n", t->item == s ? "sim" : "NAO");
	printf("left == NULL: %s, right == NULL: %s\n", t->left == NULL ? "sim" : "NAO",
		t->right == NULL ? "sim" : "NAO");
	free(t);
	return (0);
}
