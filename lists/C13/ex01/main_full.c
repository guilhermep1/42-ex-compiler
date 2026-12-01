#include "ft_btree.h"
#include "btree_util.h"

void	btree_apply_prefix(t_btree *root, void (*applyf)(void *));

int	main(void)
{
	t_btree	*t;

	t = sample_tree();
	printf("arvore: ");
	t_print(t);
	printf("\nprefix (raiz, esquerda, direita): ");
	btree_apply_prefix(t, show);
	printf("\n");
	t_free(t);
	t = node("X", 0, 0);
	printf("um no: ");
	btree_apply_prefix(t, show);
	printf("\n");
	t_free(t);
	printf("arvore vazia: ");
	btree_apply_prefix(NULL, show);
	printf("ok\n");
	return (0);
}
