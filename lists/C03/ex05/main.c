#include "tlib.h"

unsigned int	ft_strlcat(char *dest, char *src, unsigned int size);

static void	t(const char *d, char *src, unsigned int size)
{
	char			dest[64];
	unsigned int	r;

	memset(dest, 'X', sizeof(dest));
	strcpy(dest, d);
	r = ft_strlcat(dest, src, size);
	t_str(d);
	printf(" + ");
	t_str(src);
	printf(" size=%u -> retorno=%u dest=", size, r);
	t_bytes(dest, strlen(d) + strlen(src) + 2);
	printf("\n");
}

int	main(void)
{
	t("Hello ", "World", 64);
	t("Hello ", "World", 12);
	t("Hello ", "World", 11);
	t("Hello ", "World", 8);
	t("Hello ", "World", 7);
	t("Hello ", "World", 6);
	t("Hello ", "World", 3);
	t("Hello ", "World", 0);
	t("", "World", 3);
	t("", "", 1);
	t("abc", "", 10);
	return (0);
}
