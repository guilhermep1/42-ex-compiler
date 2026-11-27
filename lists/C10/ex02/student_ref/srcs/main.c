#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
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

static void	ft_mcpy(void *d, void *s, long n)
{
	while (n-- > 0)
		((unsigned char *)d)[n] = ((unsigned char *)s)[n];
}

static void	put(int fd, char *s)
{
	write(fd, s, ft_slen(s));
}

static int	to_int(char *s)
{
	int	n;

	n = 0;
	while (*s >= '0' && *s <= '9')
		n = n * 10 + (*s++ - '0');
	return (n);
}

/* Lê tudo do fd para um buffer que cresce */
static char	*slurp(int fd, long *len)
{
	char	*buf;
	char	*nb;
	long	cap;
	long	n;

	cap = 4096;
	*len = 0;
	buf = malloc(cap);
	while (buf)
	{
		n = read(fd, buf + *len, cap - *len);
		if (n < 0)
			return (free(buf), NULL);
		if (n == 0)
			return (buf);
		*len += n;
		if (*len == cap)
		{
			nb = malloc(cap * 2);
			if (nb)
				ft_mcpy(nb, buf, *len);
			free(buf);
			buf = nb;
			cap *= 2;
		}
	}
	return (NULL);
}

static int	tail_fd(int fd, int c)
{
	char	*buf;
	long	len;

	buf = slurp(fd, &len);
	if (!buf)
		return (-1);
	if (c > len)
		c = len;
	write(1, buf + len - c, c);
	free(buf);
	return (0);
}

static void	err(char *prog, char *path)
{
	put(2, basename(prog));
	put(2, ": cannot open '");
	put(2, path);
	put(2, "' for reading: ");
	put(2, strerror(errno));
	put(2, "\n");
}

int	main(int argc, char **argv)
{
	int	c;
	int	i;
	int	fd;
	int	shown;

	if (argc < 3)
		return (1);
	c = to_int(argv[2]);
	if (argc == 3)
		return (tail_fd(0, c) != 0);
	shown = 0;
	i = 3;
	while (i < argc)
	{
		fd = open(argv[i], O_RDONLY);
		if (fd < 0)
			err(argv[0], argv[i]);
		else
		{
			if (argc > 4)
			{
				put(1, shown ? "\n==> " : "==> ");
				put(1, argv[i]);
				put(1, " <==\n");
			}
			shown = 1;
			tail_fd(fd, c);
			close(fd);
		}
		i++;
	}
	return (0);
}
