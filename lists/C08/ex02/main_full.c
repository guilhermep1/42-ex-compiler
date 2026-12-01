#include <stdio.h>
#include <limits.h>
#include "ft_abs.h"
#include "ft_abs.h"

int	main(void)
{
	int	x;

	x = -5;
	printf("ABS(-42) = %d\n", ABS(-42));
	printf("ABS(42) = %d\n", ABS(42));
	printf("ABS(0) = %d\n", ABS(0));
	printf("ABS(x) com x=-5 = %d\n", ABS(x));
	printf("ABS(2 - 5) = %d\n", ABS(2 - 5));
	printf("ABS(-3 + 1) = %d\n", ABS(-3 + 1));
	printf("ABS(5 - 2) * 2 = %d\n", ABS(5 - 2) * 2);
	printf("10 - ABS(-3) = %d\n", 10 - ABS(-3));
	printf("-ABS(-7) = %d\n", -ABS(-7));
	printf("ABS(x * 2) = %d\n", ABS(x * 2));
	printf("ABS(-INT_MAX) = %d\n", ABS(-INT_MAX));
	printf("ABS(-2.5) = %.1f\n", (double)ABS(-2.5));
	return (0);
}
