#include "tlib.h"

char	*ft_strjoin(int size, char **strs, char *sep);

static void	t(int size, char **strs, char *sep)
{
	char	*r;

	r = ft_strjoin(size, strs, sep);
	printf("size=%d sep=", size);
	t_str(sep);
	printf(" -> ");
	t_str(r);
	printf("\n");
	free(r);
}

int	main(void)
{
	char	*a[] = {"Hello", "World", "42", "Sao Paulo"};
	char	*b[] = {"", "", ""};
	char	*c[] = {"so um"};

	t(4, a, " ");
	t(4, a, ", ");
	t(4, a, "");
	t(2, a, "---");
	t(1, c, "SEP");
	t(3, b, "-");
	t(3, b, "");
	t(0, a, ", ");
	t(0, NULL, ", ");
	return (0);
}
