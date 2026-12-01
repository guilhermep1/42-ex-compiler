#include "tlib.h"

int	ft_atoi(char *str);

static void	t(char *s)
{
	t_str(s);
	printf(" -> %d\n", ft_atoi(s));
}

int	main(void)
{
	t(" ---+--+1234ab567");
	t("42");
	t("0");
	t("-42");
	t("+42");
	t("--42");
	t("+-+-42");
	t("   \t\n\v\f\r 42");
	t("  - 42");
	t("4 2");
	t("42abc");
	t("abc42");
	t("");
	t("   ");
	t("-");
	t("2147483647");
	t("-2147483648");
	t("000123");
	t("-0");
	t("\x01 42");
	return (0);
}
