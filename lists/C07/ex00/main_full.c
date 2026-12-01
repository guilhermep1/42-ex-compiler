#include "tlib.h"

char	*ft_strdup(char *src);

static void	t(char *s)
{
	char	*d;

	d = ft_strdup(s);
	t_str(s);
	printf(" -> ");
	t_str(d);
	printf(" ponteiro novo: %s\n", (d && d != s) ? "sim" : "NAO");
	if (d && d != s)
	{
		d[0] = 'X';
		free(d);
	}
}

int	main(void)
{
	t("Hello World");
	t("");
	t("a");
	t("42\tSao\nPaulo");
	t("uma string bem maior para ver se o tamanho alocado esta certo, com ate o fim");
	return (0);
}
