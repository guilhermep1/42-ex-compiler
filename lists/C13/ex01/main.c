#include <stdio.h>
#include <stdlib.h>
#include "ft_btree.h"

void	btree_apply_prefix(t_btree *root, void (*applyf)(void *));

t_btree	*node(char *item, t_btree *left, t_btree *right)
{
	t_btree	*n;

	n = malloc(sizeof(t_btree));
	n->item = item;
	n->left = left;
	n->right = right;
	return (n);
}

void	print(void *item)
{
	printf("%s ", (char *)item);
}

int	main(void)
{
	t_btree	*root;

	/*        4
	**      /   \
	**     2     6
	**    / \   /
	**   1   3 5      */
	root = node("4", node("2", node("1", 0, 0), node("3", 0, 0)),
			node("6", node("5", 0, 0), 0));
	btree_apply_prefix(root, &print);
	printf("\n");
	return (0);
}
