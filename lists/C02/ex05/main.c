#include "tlib.h"

int	ft_str_is_uppercase(char *str);

static void	t(char *s)
{
	t_str(s);
	printf(" -> %d\n", ft_str_is_uppercase(s));
}

int	main(void)
{
	t("");
	t("abcdef");
	t("ABCDEF");
	t("HelloWorld");
	t("Hello World");
	t("0123456789");
	t("42abc");
	t("abc42");
	t("a");
	t("Z");
	t("5");
	t(" ");
	t("~");
	t("!@#$%^&*()");
	t("az AZ 09");
	t("tab\taqui");
	t("enter\n");
	t("\x7f");
	t("\x1f");
	t("\x80\xff");
	t("`{[@");
	return (0);
}
