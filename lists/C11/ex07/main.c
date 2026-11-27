#include "tlib.h"

void	ft_advanced_sort_string_tab(char **tab, int (*cmp)(char *, char *));

static int	ascii(char *a, char *b)
{
	return (strcmp(a, b));
}

static int	by_len(char *a, char *b)
{
	return ((int)strlen(a) - (int)strlen(b));
}

static int	reverse(char *a, char *b)
{
	return (strcmp(b, a));
}

static void	t(char **tab, int n, int (*cmp)(char *, char *), char *name)
{
	char	*orig[16];
	int		i;
	int		j;
	int		same;

	(void)cmp;
	i = -1;
	while (++i < n)
		orig[i] = tab[i];
	ft_advanced_sort_string_tab(tab, cmp);
	printf("%s: {", name);
	i = -1;
	while (++i < n)
	{
		t_str(tab[i]);
		printf("%s", i + 1 < n ? ", " : "");
	}
	same = 1;
	i = -1;
	while (++i < n)
	{
		j = 0;
		while (j < n && orig[j] != tab[i])
			j++;
		if (j == n)
			same = 0;
	}
	printf("} NULL no fim: %s, trocou ponteiros: %s\n", tab[n] == NULL ? "sim" : "NAO", same ? "sim" : "NAO");
}

int	main(void)
{
	char	*a[] = {"zebra", "apple", "Mango", "banana", "42", "", "apple", NULL};
	char	*b[] = {"b", "a", NULL};
	char	*c[] = {"sozinho", NULL};
	char	*d[] = {NULL};
	char	*e[] = {"abc", "ab", "abcd", "a", "Abc", NULL};
	char	*f[] = {"ccc", "a", "bb", "dddd", "", NULL};

	t(a, 7, ascii, "ascii");
	t(b, 2, ascii, "ascii");
	t(c, 1, ascii, "ascii");
	t(d, 0, ascii, "ascii");
	t(e, 5, ascii, "ascii");
	t(f, 5, by_len, "por tamanho");
	t(a, 7, reverse, "ascii invertido");
	return (0);
}
