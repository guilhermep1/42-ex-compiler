#include "ft_btree.h"
#include "btree_util.h"

void	*btree_search_item(t_btree *root, void *data_ref, int (*cmpf)(void *, void *));

/* compara só a primeira letra: "a1" e "a2" são "iguais" */
static int	first_char(void *a, void *b)
{
	return (((char *)a)[0] - ((char *)b)[0]);
}

static void	t(t_btree *r, char *ref, int (*cmp)(void *, void *))
{
	char	*found;

	found = btree_search_item(r, ref, cmp);
	printf("procura \"%s\" -> %s\n", ref, found ? found : "NULL");
}

int	main(void)
{
	t_btree	*r;

	r = sample_tree();
	t(r, "D", t_cmp);
	t(r, "H", t_cmp);
	t(r, "F", t_cmp);
	t(r, "Z", t_cmp);
	t_free(r);
	/* a1 é a raiz, a2 está à esquerda: na ordem infixa a2 vem primeiro */
	r = node("a1", node("a2", node("b", 0, 0), 0), node("a3", 0, 0));
	printf("arvore: ");
	t_print(r);
	printf("\n");
	t(r, "a", first_char);
	t(r, "b", first_char);
	t_free(r);
	t(NULL, "a", t_cmp);
	return (0);
}
