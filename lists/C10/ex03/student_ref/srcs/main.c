#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <libgen.h>

typedef struct s_hd
{
	unsigned char	line[16];
	unsigned char	prev[16];
	int				fill;
	long			off;
	int				have_prev;
	int				star;
}	t_hd;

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

static int	ft_mcmp(void *a, void *b, long n)
{
	long	i;

	i = 0;
	while (i < n)
	{
		if (((unsigned char *)a)[i] != ((unsigned char *)b)[i])
			return (1);
		i++;
	}
	return (0);
}

static void	put(int fd, char *s)
{
	write(fd, s, ft_slen(s));
}

static void	hex(unsigned long n, int digits)
{
	char	b[16];
	int		i;

	i = digits;
	while (i-- > 0)
	{
		b[i] = "0123456789abcdef"[n % 16];
		n /= 16;
	}
	write(1, b, digits);
}

static void	print_line(t_hd *h)
{
	int	i;

	if (h->fill == 16 && h->have_prev && !ft_mcmp(h->line, h->prev, 16))
	{
		if (!h->star)
			put(1, "*\n");
		h->star = 1;
		return ;
	}
	h->star = 0;
	hex(h->off, 8);
	put(1, " ");
	i = -1;
	while (++i < 16)
	{
		if (i == 8)
			put(1, " ");
		if (i < h->fill)
		{
			put(1, " ");
			hex(h->line[i], 2);
		}
		else
			put(1, "   ");
	}
	put(1, "  |");
	i = -1;
	while (++i < h->fill)
		write(1, (h->line[i] >= 32 && h->line[i] < 127) ? (char *)&h->line[i] : ".", 1);
	put(1, "|\n");
	ft_mcpy(h->prev, h->line, 16);
	h->have_prev = 1;
}

static void	feed(t_hd *h, unsigned char *buf, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		h->line[h->fill++] = buf[i++];
		if (h->fill == 16)
		{
			print_line(h);
			h->off += 16;
			h->fill = 0;
		}
	}
}

int	main(int argc, char **argv)
{
	t_hd			h;
	unsigned char	buf[4096];
	int				i;
	int				fd;
	int				n;

	h.fill = 0;
	h.off = 0;
	h.have_prev = 0;
	h.star = 0;
	i = 2;
	while (i < argc)
	{
		fd = open(argv[i], O_RDONLY);
		if (fd < 0)
		{
			put(2, basename(argv[0]));
			put(2, ": ");
			put(2, argv[i]);
			put(2, ": ");
			put(2, strerror(errno));
			put(2, "\n");
		}
		else
		{
			n = read(fd, buf, sizeof(buf));
			while (n > 0)
			{
				feed(&h, buf, n);
				n = read(fd, buf, sizeof(buf));
			}
			close(fd);
		}
		i++;
	}
	if (h.fill)
		print_line(&h);
	if (h.off + h.fill)
	{
		hex(h.off + h.fill, 8);
		put(1, "\n");
	}
	return (0);
}
