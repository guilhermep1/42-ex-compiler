#include <fcntl.h>
#include <unistd.h>

static void	err(char *s)
{
	int	i;

	i = 0;
	while (s[i])
		i++;
	write(2, s, i);
}

int	main(int argc, char **argv)
{
	int		fd;
	int		n;
	char	buf[4096];

	if (argc < 2)
		return (err("File name missing.\n"), 1);
	if (argc > 2)
		return (err("Too many arguments.\n"), 1);
	fd = open(argv[1], O_RDONLY);
	if (fd < 0)
		return (err("Cannot read file.\n"), 1);
	n = read(fd, buf, sizeof(buf));
	while (n > 0)
	{
		write(1, buf, n);
		n = read(fd, buf, sizeof(buf));
	}
	close(fd);
	if (n < 0)
		return (err("Cannot read file.\n"), 1);
	return (0);
}
