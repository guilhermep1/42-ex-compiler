/* Helpers das mains da C13 (não usam as funções do aluno). */
#ifndef BTREE_UTIL_H
# define BTREE_UTIL_H
# include "tlib.h"

static inline t_btree	*n(char *item, t_btree *left, t_btree *right)
{
	t_btree	*t;

	t = malloc(sizeof(t_btree));
	t->item = item;
	t->left = left;
	t->right = right;
	return (t);
}

/* Árvore de exemplo:
**            F
**          /   \
**         B     G
**        / \     \
**       A   D     I
**          / \   /
**         C   E H
*/
static inline t_btree	*sample_tree(void)
{
	return (n("F", n("B", n("A", 0, 0), n("D", n("C", 0, 0), n("E", 0, 0))),
			n("G", 0, n("I", n("H", 0, 0), 0))));
}

/* Mostra a estrutura: item(esquerda,direita) */
static inline void	t_print(t_btree *t)
{
	if (!t)
	{
		printf("-");
		return ;
	}
	printf("%s", (char *)t->item);
	if (t->left || t->right)
	{
		printf("(");
		t_print(t->left);
		printf(",");
		t_print(t->right);
		printf(")");
	}
}

static inline void	t_free(t_btree *t)
{
	if (!t)
		return ;
	t_free(t->left);
	t_free(t->right);
	free(t);
}

static inline void	show(void *item)
{
	printf("%s ", (char *)item);
}

static inline int	t_cmp(void *a, void *b)
{
	return (strcmp((char *)a, (char *)b));
}
#endif
