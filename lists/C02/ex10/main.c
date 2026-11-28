#include "tlib.h"

unsigned int	ft_strlcpy(char *dest, char *src, unsigned int size);

static void	t(char *src, unsigned int size)
{
	char			dest[64];
	unsigned int	r;

	memset(dest, 'X', sizeof(dest));
	r = ft_strlcpy(dest, src, size);
	t_str(src);
	printf(" size=%u -> retorno=%u dest=", size, r);
	t_bytes(dest, size + 2 > sizeof(dest) ? sizeof(dest) : size + 2);
	printf("\n");
}

int	main(void)
{
	t("Hello World", 64);
	t("Hello World", 12);
	t("Hello World", 11);
	t("Hello World", 5);
	t("Hello World", 1);
	t("Hello World", 0);
	t("", 10);
	t("", 0);
	t("a", 2);
	return (0);
}
