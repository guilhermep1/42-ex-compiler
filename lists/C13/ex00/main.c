#include <stdio.h>
#include "ft_btree.h"

t_btree	*btree_create_node(void *item);

int	main(void)
{
	t_btree	*n;

	n = btree_create_node("42");
	printf("%s\n", (char *)n->item);
	printf("%d %d\n", n->left == NULL, n->right == NULL);
	return (0);
}
