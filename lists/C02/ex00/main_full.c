#include "tlib.h"

char	*ft_strcpy(char *dest, char *src);

static void	t(char *src)
{
	char	dest[64];
	char	*r;

	memset(dest, 'X', sizeof(dest));
	r = ft_strcpy(dest, src);
	t_str(src);
	printf(" -> dest=");
	t_bytes(dest, strlen(src) + 3);
	printf(" retorno==dest: %s\n", r == dest ? "sim" : "NAO");
}

int	main(void)
{
	t("Hello World");
	t("");
	t("a");
	t("42 Sao Paulo\n");
	t("antes\0depois");
	return (0);
}
