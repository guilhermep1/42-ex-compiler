#include <stdio.h>
#include <stdlib.h>
#include "ft_btree.h"

void	btree_apply_by_level(t_btree *root,
		void (*applyf)(void *item, int current_level, int is_first_elem));

t_btree	*node(char *item, t_btree *left, t_btree *right)
{
	t_btree	*n;

	n = malloc(sizeof(t_btree));
	n->item = item;
	n->left = left;
	n->right = right;
	return (n);
}

void	print(void *item, int level, int is_first)
{
	printf("%s nivel=%d primeiro=%d\n", (char *)item, level, is_first);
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
	btree_apply_by_level(root, &print);
	return (0);
}
