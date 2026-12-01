#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ft_btree.h"

void	*btree_search_item(t_btree *root, void *data_ref,
		int (*cmpf)(void *, void *));

t_btree	*node(char *item, t_btree *left, t_btree *right)
{
	t_btree	*n;

	n = malloc(sizeof(t_btree));
	n->item = item;
	n->left = left;
	n->right = right;
	return (n);
}

int	cmp(void *a, void *b)
{
	return (strcmp(a, b));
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
	printf("%s\n", (char *)btree_search_item(root, "3", &cmp));
	printf("%s\n", (char *)btree_search_item(root, "6", &cmp));
	printf("%d\n", btree_search_item(root, "9", &cmp) == NULL);
	return (0);
}
