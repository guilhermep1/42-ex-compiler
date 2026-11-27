#include <unistd.h>

static void	put(char *s)
{
	while (*s)
		write(1, s++, 1);
	write(1, "\n", 1);
}

int	main(int argc, char **argv)
{
	while (--argc > 0)
		put(argv[argc]);
	return (0);
}
