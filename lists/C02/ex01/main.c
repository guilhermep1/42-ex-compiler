#include "tlib.h"

char	*ft_strncpy(char *dest, char *src, unsigned int n);

static void	t(char *src, unsigned int n)
{
	char	dest[64];
	char	*r;

	memset(dest, 'X', sizeof(dest));
	r = ft_strncpy(dest, src, n);
	t_str(src);
	printf(" n=%u -> dest=", n);
	t_bytes(dest, n + 2);
	printf(" retorno==dest: %s\n", r == dest ? "sim" : "NAO");
}

int	main(void)
{
	t("Hello", 3);
	t("Hello", 5);
	t("Hello", 6);
	t("Hello", 10);
	t("Hello", 0);
	t("", 4);
	t("abc\0def", 7);
	return (0);
}
