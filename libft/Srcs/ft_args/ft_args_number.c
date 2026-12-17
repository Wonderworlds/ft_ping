#include "ft_args_internal.h"
#include <limits.h>

static int	digit_value(char c)
{
	if (c >= '0' && c <= '9')
		return (c - '0');
	if (c >= 'a' && c <= 'z')
		return (c - 'a' + 10);
	if (c >= 'A' && c <= 'Z')
		return (c - 'A' + 10);
	return (99);
}

static int	read_base(const char **str)
{
	if ((*str)[0] == '0' && ((*str)[1] == 'x' || (*str)[1] == 'X')
		&& digit_value((*str)[2]) < 16)
	{
		*str += 2;
		return (16);
	}
	if ((*str)[0] == '0')
		return (8);
	return (10);
}

static int	accumulate(const char **str, int base, unsigned long limit,
		unsigned long *acc)
{
	int	overflow;
	int	digit;

	overflow = 0;
	*acc = 0;
	digit = digit_value(**str);
	while (digit < base)
	{
		if (*acc > (limit - digit) / base)
			overflow = 1;
		else
			*acc = *acc * base + digit;
		(*str)++;
		digit = digit_value(**str);
	}
	return (overflow);
}

static void	store(int negative, unsigned long acc, long *out)
{
	if (negative && acc > 0)
		*out = -(long)(acc - 1) - 1;
	else
		*out = (long)acc;
}

/*
** Same rules as strtol(str, &end, 0): decimal, 0x hexadecimal or 0 octal,
** optional sign. *end is left on the first character not used, or on str
** when there is no number. Returns 1 on overflow (*out is then LONG_MIN
** or LONG_MAX), 0 otherwise.
*/
int	ft_args_to_long(const char *str, long *out, const char **end)
{
	const char		*cursor;
	unsigned long	acc;
	unsigned long	limit;
	int				negative;
	int				overflow;

	cursor = str;
	negative = (*cursor == '-');
	if (*cursor == '-' || *cursor == '+')
		cursor++;
	limit = LONG_MAX;
	if (negative)
		limit = (unsigned long)LONG_MAX + 1;
	if (digit_value(*cursor) >= 10)
	{
		*end = str;
		*out = 0;
		return (0);
	}
	overflow = accumulate(&cursor, read_base(&cursor), limit, &acc);
	*end = cursor;
	store(negative, acc, out);
	if (overflow && negative)
		*out = LONG_MIN;
	else if (overflow)
		*out = LONG_MAX;
	return (overflow);
}
