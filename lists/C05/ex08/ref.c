#include <unistd.h>

static int	safe(int *pos, int col, int row)
{
	int	i;
	int	d;

	i = 0;
	while (i < col)
	{
		d = pos[i] - row;
		if (d == 0 || d == col - i || d == i - col)
			return (0);
		i++;
	}
	return (1);
}

static int	solve(int *pos, int col)
{
	int		row;
	int		count;
	char	c;
	int		i;

	if (col == 10)
	{
		i = 0;
		while (i < 10)
		{
			c = pos[i++] + '0';
			write(1, &c, 1);
		}
		write(1, "\n", 1);
		return (1);
	}
	count = 0;
	row = 0;
	while (row < 10)
	{
		if (safe(pos, col, row))
		{
			pos[col] = row;
			count += solve(pos, col + 1);
		}
		row++;
	}
	return (count);
}

int	ft_ten_queens_puzzle(void)
{
	int	pos[10];

	return (solve(pos, 0));
}
