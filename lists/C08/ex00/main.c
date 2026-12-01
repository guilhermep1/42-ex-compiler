#include "ft.h"

/* Só compila (cc -c): se faltar um protótipo no ft.h ou algum estiver
** diferente do subject, dá erro de compilação. */
int	main(void)
{
	void	(*f1)(char);
	void	(*f2)(int *, int *);
	void	(*f3)(char *);
	int		(*f4)(char *);
	int		(*f5)(char *, char *);

	f1 = &ft_putchar;
	f2 = &ft_swap;
	f3 = &ft_putstr;
	f4 = &ft_strlen;
	f5 = &ft_strcmp;
	(void)f1;
	(void)f2;
	(void)f3;
	(void)f4;
	(void)f5;
	return (0);
}
