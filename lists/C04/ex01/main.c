#include "tlib.h"

void	ft_putstr(char *str);

static void	t(char *s)
{
	write(1, "[", 1);
	ft_putstr(s);
	write(1, "]\n", 2);
}

int	main(void)
{
	t("Hello World");
	t("");
	t("a");
	t("com\ttab e\nquebra de linha");
	t("  espacos  ");
	t("nao imprime depois do \0 isso aqui");
	return (0);
}
