#include <unistd.h>

static void	put(char *s)
{
	while (*s)
		write(1, s++, 1);
	write(1, "\n", 1);
}

static int	cmp(char *a, char *b)
{
	while (*a && *a == *b)
	{
		a++;
		b++;
	}
	return ((unsigned char)*a - (unsigned char)*b);
}

int	main(int argc, char **argv)
{
	int		i;
	int		j;
	char	*t;

	i = 1;
	while (i < argc)
	{
		j = i + 1;
		while (j < argc)
		{
			if (cmp(argv[i], argv[j]) > 0)
			{
				t = argv[i];
				argv[i] = argv[j];
				argv[j] = t;
			}
			j++;
		}
		i++;
	}
	i = 1;
	while (i < argc)
		put(argv[i++]);
	return (0);
}
