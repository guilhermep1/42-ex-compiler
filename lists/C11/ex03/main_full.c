#include "tlib.h"

int	ft_count_if(char **tab, int length, int (*f)(char *));

static int	has_digit(char *s)
{
	while (*s)
		if (*s >= '0' && *s++ <= '9')
			return (7);
	return (0);
}

static void	t(char **tab, int length)
{
	printf("length=%d -> %d\n", length, ft_count_if(tab, length, has_digit));
}

int	main(void)
{
	char	*a[] = {"42", "abc", "a1", "", "xyz", "9", "SP42", NULL};

	t(a, 7);
	t(a, 3);
	t(a, 2);
	t(a, 1);
	t(a, 0);
	return (0);
}
