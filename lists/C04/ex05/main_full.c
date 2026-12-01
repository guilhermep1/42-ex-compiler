#include "tlib.h"

int	ft_atoi_base(char *str, char *base);

static void	t(char *s, char *base)
{
	t_str(s);
	printf(" em ");
	t_str(base);
	printf(" -> %d\n", ft_atoi_base(s, base));
}

int	main(void)
{
	t("42", "0123456789");
	t("101010", "01");
	t("2A", "0123456789ABCDEF");
	t("ff", "0123456789abcdef");
	t("FF", "0123456789abcdef");
	t("vn", "poneyvif");
	t("  \t\n -+-2a", "0123456789abcdef");
	t("--101", "01");
	t("-101", "01");
	t("1012", "01");
	t("z101", "01");
	t("", "01");
	t("7fffffff", "0123456789abcdef");
	t("-80000000", "0123456789abcdef");
	t("bab", "ab");
	printf("-- bases invalidas (deve retornar 0) --\n");
	t("42", "");
	t("42", "0");
	t("42", "01234567890");
	t("42", "01+");
	t("42", "-01");
	t("42", "01 ");
	t("42", "01\t");
	return (0);
}
