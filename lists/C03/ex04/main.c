#include "tlib.h"

char	*ft_strstr(char *str, char *to_find);

static void	t(char *s, char *f)
{
	char	*r;

	r = ft_strstr(s, f);
	t_str(s);
	printf(" procura ");
	t_str(f);
	if (r)
	{
		printf(" -> posicao %ld: ", (long)(r - s));
		t_str(r);
		printf("\n");
	}
	else
		printf(" -> NULL\n");
}

int	main(void)
{
	t("Hello World", "World");
	t("Hello World", "Hello");
	t("Hello World", "o");
	t("Hello World", "xyz");
	t("Hello World", "");
	t("", "");
	t("", "a");
	t("aaab", "aab");
	t("abcabcabd", "abcabd");
	t("abc", "abcd");
	t("Hello World", "world");
	t("final", "l");
	return (0);
}
