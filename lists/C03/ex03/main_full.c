#include "tlib.h"

char	*ft_strncat(char *dest, char *src, unsigned int nb);

static void	t(const char *d, char *src, unsigned int nb)
{
	char	dest[64];
	char	*r;

	memset(dest, 'X', sizeof(dest));
	strcpy(dest, d);
	r = ft_strncat(dest, src, nb);
	t_str(d);
	printf(" + ");
	t_str(src);
	printf(" nb=%u -> ", nb);
	t_bytes(dest, strlen(d) + strlen(src) + 2);
	printf(" retorno==dest: %s\n", r == dest ? "sim" : "NAO");
}

int	main(void)
{
	t("Hello ", "World", 5);
	t("Hello ", "World", 3);
	t("Hello ", "World", 10);
	t("Hello ", "World", 0);
	t("", "World", 2);
	t("Hello", "", 4);
	t("", "", 0);
	return (0);
}
