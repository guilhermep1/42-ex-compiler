#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <libgen.h>

static int	ft_slen(char *s)
{
	int	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

static void	put(int fd, char *s)
{
	write(fd, s, ft_slen(s));
}

static int	cat_fd(int fd)
{
	char	buf[29000];
	int		n;

	n = read(fd, buf, sizeof(buf));
	while (n > 0)
	{
		write(1, buf, n);
		n = read(fd, buf, sizeof(buf));
	}
	return (n);
}

static int	cat_file(char *prog, char *path)
{
	int	fd;

	fd = open(path, O_RDONLY);
	if (fd < 0 || cat_fd(fd) < 0)
	{
		put(2, basename(prog));
		put(2, ": ");
		put(2, path);
		put(2, ": ");
		put(2, strerror(errno));
		put(2, "\n");
		if (fd >= 0)
			close(fd);
		return (1);
	}
	close(fd);
	return (0);
}

int	main(int argc, char **argv)
{
	int	i;
	int	ret;

	if (argc == 1)
		return (cat_fd(0) < 0);
	ret = 0;
	i = 1;
	while (i < argc)
		ret |= cat_file(argv[0], argv[i++]);
	return (ret);
}
