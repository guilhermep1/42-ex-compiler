#include <stdlib.h>
#include "ft_btree.h"

__attribute__((weak))
t_btree	*btree_create_node(void *item)
{
	t_btree	*n;

	n = malloc(sizeof(t_btree));
	if (!n)
		return (NULL);
	n->item = item;
	n->left = NULL;
	n->right = NULL;
	return (n);
}
