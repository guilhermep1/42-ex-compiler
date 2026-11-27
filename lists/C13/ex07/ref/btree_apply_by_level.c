#include <stdlib.h>
#include "ft_btree.h"

static int	depth(t_btree *r)
{
	int	a;
	int	b;

	if (!r)
		return (0);
	a = depth(r->left);
	b = depth(r->right);
	if (a > b)
		return (a + 1);
	return (b + 1);
}

static void	visit(t_btree *r, int target, int level, int *first,
		void (*applyf)(void *, int, int))
{
	if (!r)
		return ;
	if (level == target)
	{
		(*applyf)(r->item, level, *first);
		*first = 0;
		return ;
	}
	visit(r->left, target, level + 1, first, applyf);
	visit(r->right, target, level + 1, first, applyf);
}

void	btree_apply_by_level(t_btree *root,
		void (*applyf)(void *item, int current_level, int is_first_elem))
{
	int	h;
	int	lv;
	int	first;

	h = depth(root);
	lv = 0;
	while (lv < h)
	{
		first = 1;
		visit(root, lv, 0, &first, applyf);
		lv++;
	}
}
