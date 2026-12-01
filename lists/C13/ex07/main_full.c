#include "ft_btree.h"
#include "btree_util.h"

void	btree_apply_by_level(t_btree *root, void (*applyf)(void *item, int current_level, int is_first_elem));

static void	f(void *item, int level, int first)
{
	if (first)
		printf("\nnivel %d:", level);
	printf(" %s", (char *)item);
	if (first != 0 && first != 1)
		printf("(is_first=%d?)", first);
}

static void	t(t_btree *r)
{
	t_print(r);
	btree_apply_by_level(r, f);
	printf("\n---\n");
	t_free(r);
}

int	main(void)
{
	t(sample_tree());
	t(node("so", 0, 0));
	t(node("a", 0, node("b", node("c", 0, 0), 0)));
	t(node("1", node("2", node("4", 0, 0), node("5", 0, 0)), node("3", node("6", 0, 0), node("7", 0, 0))));
	printf("arvore vazia:");
	btree_apply_by_level(NULL, f);
	printf(" ok\n");
	return (0);
}
