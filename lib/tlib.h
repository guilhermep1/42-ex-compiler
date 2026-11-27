/* Helpers usados pelas mains do tester. */
#ifndef TLIB_H
# define TLIB_H
# include <stdio.h>
# include <string.h>
# include <stdlib.h>
# include <limits.h>
# include <unistd.h>

/* Mostra n bytes de s, escapando os não imprimíveis (\0, \n, \xff...) */
static inline void	t_bytes(const char *s, size_t n)
{
	size_t			i;
	unsigned char	c;

	putchar('"');
	i = 0;
	while (i < n)
	{
		c = (unsigned char)s[i++];
		if (c == '\0')
			printf("\\0");
		else if (c == '\n')
			printf("\\n");
		else if (c == '\t')
			printf("\\t");
		else if (c == '"' || c == '\\')
			printf("\\%c", c);
		else if (c < 32 || c > 126)
			printf("\\x%02x", c);
		else
			putchar(c);
	}
	putchar('"');
}

/* Mostra uma string terminada em \0 */
static inline void	t_str(const char *s)
{
	if (!s)
		printf("(NULL)");
	else
		t_bytes(s, strlen(s));
}

static inline int	t_sign(int n)
{
	return ((n > 0) - (n < 0));
}

#endif
