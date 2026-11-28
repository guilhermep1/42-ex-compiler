#include "ft_btree.h"
#include "btree_util.h"

int	btree_level_count(t_btree *root);

static void	t(t_btree *r)
{
	t_print(r);
	printf(" -> %d\n", btree_level_count(r));
	t_free(r);
}

int	main(void)
{
	t(NULL);
	t(node("a", 0, 0));
	t(node("a", node("b", 0, 0), 0));
	t(node("a", 0, node("b", 0, node("c", 0, 0))));
	t(sample_tree());
	t(node("a", node("b", node("c", node("d", node("e", 0, 0), 0), 0), 0), node("f", 0, 0)));
	return (0);
}
