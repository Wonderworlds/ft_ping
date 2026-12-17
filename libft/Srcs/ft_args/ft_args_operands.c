#include "ft_args_internal.h"

/*
** Number of operands allowed: at least min, at most max (-1: no limit).
** missing is the message printed when there are fewer than min, NULL
** gives "missing operand".
*/
void	ft_args_set_operands(t_args *args, int min, int max,
		const char *missing)
{
	args->min_pos = min;
	args->max_pos = max;
	args->missing = missing;
}

void	ft_args_check_operands(t_args *args)
{
	if (args->npos < args->min_pos)
	{
		if (args->missing)
			ft_args_usage_error(args, "%s", args->missing);
		else
			ft_args_usage_error(args, "missing operand");
	}
	else if (args->max_pos >= 0 && args->npos > args->max_pos)
		ft_args_usage_error(args, "extra operand '%s'",
			args->pos[args->max_pos]);
	else if (args->pos)
		args->pos[args->npos] = NULL;
}

/*
** Operands found by ft_args_parse, ended by NULL. count may be NULL.
*/
char	**ft_args_get(const t_args *args, int *count)
{
	if (count)
		*count = args->npos;
	return (args->pos);
}
