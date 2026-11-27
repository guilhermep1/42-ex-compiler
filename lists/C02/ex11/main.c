#include "tlib.h"

void	ft_putstr_non_printable(char *str);

static void	t(char *s)
{
	write(1, "[", 1);
	ft_putstr_non_printable(s);
	write(1, "]\n", 2);
}

int	main(void)
{
	t("Coucou\ntu vas bien ?");
	t("Hello\nHow are you?");
	t("");
	t("tudo imprimivel ~!@#$%^&*() 0123456789");
	t("\x01\x02\x03\x0e\x0f\x10\x1f");
	t("\t\v\f\r");
	t("del:\x7f");
	t("\x1b[31m");
	t("acima de 127: \x80\xa0\xff");
	return (0);
}
