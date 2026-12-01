/* main do subject + um printf para conferir */
#include <stdio.h>
#include "ft_point.h"

void	set_point(t_point *point)
{
	point->x = 42;
	point->y = 21;
}

int	main(void)
{
	t_point	point;

	set_point(&point);
	printf("x = %d, y = %d\n", (int)point.x, (int)point.y);
	return (0);
}
