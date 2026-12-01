#include <stdio.h>
#include <string.h>
#include "ft_btree.h"

void	btree_insert_data(t_btree **root, void *item,
		int (*cmpf)(void *, void *));

int	cmp(void *a, void *b)
{
	return (strcmp(a, b));
}

void	print_infix(t_btree *root)
{
	if (!root)
		return ;
	print_infix(root->left);
	printf("%s ", (char *)root->item);
	print_infix(root->right);
}

int	main(void)
{
	t_btree	*root;

	root = NULL;
	btree_insert_data(&root, "4", &cmp);
	btree_insert_data(&root, "2", &cmp);
	btree_insert_data(&root, "6", &cmp);
	btree_insert_data(&root, "1", &cmp);
	btree_insert_data(&root, "5", &cmp);
	print_infix(root);
	printf("\n");
	printf("%s %s %s\n", (char *)root->item, (char *)root->left->item,
		(char *)root->right->item);
	return (0);
}
