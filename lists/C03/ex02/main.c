#include "tlib.h"

char	*ft_strcat(char *dest, char *src);

static void	t(const char *d, char *src)
{
	char	dest[64];
	char	*r;

	memset(dest, 'X', sizeof(dest));
	strcpy(dest, d);
	r = ft_strcat(dest, src);
	t_str(d);
	printf(" + ");
	t_str(src);
	printf(" -> ");
	t_bytes(dest, strlen(d) + strlen(src) + 2);
	printf(" retorno==dest: %s\n", r == dest ? "sim" : "NAO");
}

int	main(void)
{
	t("Hello ", "World");
	t("", "World");
	t("Hello", "");
	t("", "");
	t("42", "Sao Paulo");
	t("a", "b");
	return (0);
}
