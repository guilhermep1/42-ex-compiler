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
	t(n("a", 0, 0));
	t(n("a", n("b", 0, 0), 0));
	t(n("a", 0, n("b", 0, n("c", 0, 0))));
	t(sample_tree());
	t(n("a", n("b", n("c", n("d", n("e", 0, 0), 0), 0), 0), n("f", 0, 0)));
	return (0);
}
