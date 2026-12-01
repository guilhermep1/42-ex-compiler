#include "tlib.h"

int	ft_any(char **tab, int (*f)(char *));

static int	g_calls;

static int	starts_with_a(char *s)
{
	g_calls++;
	return (s[0] == 'a');
}

static int	is_empty(char *s)
{
	g_calls++;
	return (s[0] == '\0' ? 42 : 0);
}

static void	t(char **tab, int (*f)(char *), char *name)
{
	int	r;

	g_calls = 0;
	r = ft_any(tab, f);
	printf("%s -> %d\n", name, r);
}

int	main(void)
{
	char	*a[] = {"banana", "abacaxi", "uva", NULL};
	char	*b[] = {"banana", "uva", NULL};
	char	*c[] = {NULL};
	char	*d[] = {"x", "", "y", NULL};
	char	*e[] = {"abc", NULL};

	t(a, starts_with_a, "algum comeca com a {banana, abacaxi, uva}");
	t(b, starts_with_a, "algum comeca com a {banana, uva}");
	t(c, starts_with_a, "array vazio {}");
	t(d, is_empty, "alguma vazia (f retorna 42) {x, \"\", y}");
	t(e, starts_with_a, "{abc}");
	return (0);
}
