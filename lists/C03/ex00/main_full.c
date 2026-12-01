#include "tlib.h"

int	ft_strcmp(char *s1, char *s2);

/* Só o SINAL do retorno é garantido pelo man strcmp, então é o que comparamos. */
static void	t(char *a, char *b)
{
	t_str(a);
	printf(" vs ");
	t_str(b);
	printf(" -> sinal %d\n", t_sign(ft_strcmp(a, b)));
}

int	main(void)
{
	t("abc", "abc");
	t("abc", "abd");
	t("abd", "abc");
	t("abc", "ab");
	t("ab", "abc");
	t("", "");
	t("", "a");
	t("a", "");
	t("Hello", "hello");
	t("42", "4");
	t("abc", "abc\0xyz");
	t("\x80", "a");
	t("a", "\xff");
	return (0);
}
