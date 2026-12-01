#include "tlib.h"

char	**ft_split(char *str, char *charset);

static void	t(char *s, char *set)
{
	char	**r;
	int		i;

	r = ft_split(s, set);
	t_str(s);
	printf(" separadores ");
	t_str(set);
	printf(" -> ");
	if (!r)
	{
		printf("NULL\n");
		return ;
	}
	printf("{");
	i = 0;
	while (r[i])
	{
		t_str(r[i]);
		printf(", ");
		free(r[i]);
		i++;
	}
	printf("NULL} (%d palavras)\n", i);
	free(r);
}

int	main(void)
{
	t("Hello World 42", " ");
	t("   muitos   espacos   ", " ");
	t("a,b;c d", ",; ");
	t(",,,a,,,b,,,", ",");
	t("", " ");
	t("     ", " ");
	t("semseparador", " ");
	t("semseparador", "");
	t("x", "x");
	t("abcabcabc", "b");
	t("linha1\nlinha2\tcoluna", "\n\t");
	t("um-dois_tres+quatro", "-_+");
	return (0);
}
