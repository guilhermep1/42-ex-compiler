#include "tlib.h"

void	*ft_print_memory(void *addr, unsigned int size);

/*
** Os buffers são alinhados em 64 KiB: assim os 4 últimos dígitos hex do
** endereço são o deslocamento dentro do buffer. A linha "base:" permite ao
** filtro (filter.sh) conferir se o endereço impresso pelo aluno está certo,
** já que o endereço real muda a cada execução.
*/
static void	t(const void *data, unsigned int size)
{
	void	*buf;
	void	*r;

	if (posix_memalign(&buf, 65536, size + 16) != 0)
		return ;
	memcpy(buf, data, size);
	printf("base: %016lx size=%u\n", (unsigned long)buf, size);
	r = ft_print_memory(buf, size);
	printf("retorno==addr: %s\n", r == buf ? "sim" : "NAO");
	free(buf);
}

int	main(void)
{
	char	all[256];
	int		i;
	char	ex[] = "Bonjour les aminches\t\n\tc\a est fou\ttout\tce qu on "
		"peut faire avec\t\n\tprint_memory\n\n\n\tlol.lol\n ";

	t(ex, sizeof(ex));
	t("0123456789abcdef", 16);
	t("0123456789abcdefg", 17);
	t("A", 1);
	t("AB", 2);
	t("ABC", 3);
	t("Hello", 0);
	i = 0;
	while (i < 256)
	{
		all[i] = (char)i;
		i++;
	}
	t(all, 256);
	return (0);
}
