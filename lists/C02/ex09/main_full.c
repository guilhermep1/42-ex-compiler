#include "tlib.h"

char	*ft_strcapitalize(char *str);

static void	t(const char *s)
{
	char	buf[128];
	char	*r;

	strcpy(buf, s);
	r = ft_strcapitalize(buf);
	t_str(s);
	printf(" -> ");
	t_str(buf);
	printf(" retorno==str: %s\n", r == buf ? "sim" : "NAO");
}

int	main(void)
{
	t("hello world");
	t("HELLO WORLD");
	t("HeLLo WoRLd");
	t("");
	t("abcdefghijklmnopqrstuvwxyz");
	t("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
	t("0123456789 !@#$%^&*()");
	t("`az{ @AZ[");
	t("hi, how are you? 42words forty-two; fifty+and+one");
	t("a");
	t("   espacos   no   inicio");
	t("salut, comment tu vas ? 42mots quarante-deux; cinquante+et+un");
	t("x\ty\nz");
	return (0);
}
