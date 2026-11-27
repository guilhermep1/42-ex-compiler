#include "tlib.h"

int	ft_strncmp(char *s1, char *s2, unsigned int n);

/* Só o SINAL do retorno é garantido pelo man strncmp, então é o que comparamos. */
static void	t(char *a, char *b, unsigned int n)
{
	t_str(a);
	printf(" vs ");
	t_str(b);
	printf(" n=%u -> sinal %d\n", n, t_sign(ft_strncmp(a, b, n)));
}

int	main(void)
{
	t("abc", "abc", 3);
	t("abc", "abd", 3);
	t("abc", "abd", 2);
	t("abd", "abc", 10);
	t("abc", "ab", 3);
	t("abc", "ab", 2);
	t("ab", "abc", 3);
	t("", "", 5);
	t("", "a", 1);
	t("a", "", 1);
	t("xyz", "abc", 0);
	t("Hello", "hello", 1);
	t("abc", "abc", 100);
	t("\x80", "a", 1);
	return (0);
}
