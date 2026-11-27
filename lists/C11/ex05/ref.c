#include <unistd.h>

static int	ft_atoi(char *s)
{
	int	sign;
	int	r;

	while (*s == ' ' || (*s >= 9 && *s <= 13))
		s++;
	sign = 1;
	while (*s == '+' || *s == '-')
		if (*s++ == '-')
			sign = -sign;
	r = 0;
	while (*s >= '0' && *s <= '9')
		r = r * 10 - (*s++ - '0');
	return (-r * sign);
}

static void	putnbr(long n)
{
	char	c;

	if (n < 0)
	{
		write(1, "-", 1);
		n = -n;
	}
	if (n >= 10)
		putnbr(n / 10);
	c = n % 10 + '0';
	write(1, &c, 1);
}

static int	add(int a, int b) { return (a + b); }
static int	sub(int a, int b) { return (a - b); }
static int	mul(int a, int b) { return (a * b); }
static int	dvd(int a, int b) { return (a / b); }
static int	mod(int a, int b) { return (a % b); }

int	main(int argc, char **argv)
{
	int		(*f[5])(int, int);
	char	*ops;
	int		i;
	int		b;

	if (argc != 4)
		return (0);
	f[0] = add;
	f[1] = sub;
	f[2] = mul;
	f[3] = dvd;
	f[4] = mod;
	ops = "+-*/%";
	i = 0;
	while (ops[i] && !(argv[2][0] == ops[i] && argv[2][1] == '\0'))
		i++;
	b = ft_atoi(argv[3]);
	if (!ops[i])
		write(1, "0", 1);
	else if (i == 3 && b == 0)
		write(1, "Stop : division by zero", 23);
	else if (i == 4 && b == 0)
		write(1, "Stop : modulo by zero", 21);
	else
		putnbr(f[i](ft_atoi(argv[1]), b));
	write(1, "\n", 1);
	return (0);
}
