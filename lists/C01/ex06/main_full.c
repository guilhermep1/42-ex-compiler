#include "tlib.h"

int	ft_strlen(char *str);

static void	t(char *s)
{
	t_str(s);
	printf(" -> %d\n", ft_strlen(s));
}

int	main(void)
{
	t("Hello World");
	t("");
	t("a");
	t("42");
	t("com\ttab\n");
	t("antes\0depois");
	t("uma string bem maior que as outras para ver se conta tudo certinho ate o fim");
	return (0);
}
