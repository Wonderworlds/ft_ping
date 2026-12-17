#include "ft_args_internal.h"
#include <limits.h>

static void	get_bounds(const t_opt *opt, long *min, long *max)
{
	*min = opt->min;
	*max = opt->max;
	if (*min == 0 && *max == 0)
	{
		*min = INT_MIN;
		*max = INT_MAX;
	}
	if (*min < INT_MIN)
		*min = INT_MIN;
	if (*max > INT_MAX)
		*max = INT_MAX;
}

/*
** When min >= 0 the option is unsigned: like strtoul in inetutils, a
** negative value wraps to a huge number and is reported as too big.
*/
static int	apply_int(t_args *args, const t_opt *opt, const char *value)
{
	const char	*end;
	long		number;
	long		min;
	long		max;

	ft_args_to_long(value, &number, &end);
	if (end == value || *end != '\0')
		return (ft_args_error(args, "invalid value (`%s' near `%s')",
				value, end));
	get_bounds(opt, &min, &max);
	if (number > max || (number < 0 && min >= 0))
		return (ft_args_error(args, "option value too big: %s", value));
	if (number < min)
		return (ft_args_error(args, "option value too small: %s", value));
	*(int *)opt->dest = (int)number;
	return (0);
}

static int	run_callback(t_args *args, const t_opt *opt, const char *value)
{
	if (opt->cb(args, value, opt->dest) == 0)
		return (0);
	if (args->status == ARGS_OK)
		args->status = ARGS_ERROR;
	return (-1);
}

/*
** Stores the value of a recognized option. value is NULL for options that
** take none. Returns 0, or -1 with args->status set to ARGS_ERROR.
*/
int	ft_args_apply(t_args *args, const t_opt *opt, const char *value)
{
	if (opt->type == ARG_FLAG)
		*(int *)opt->dest = 1;
	else if (opt->type == ARG_COUNT)
		*(int *)opt->dest += 1;
	else if (opt->type == ARG_STR)
		*(const char **)opt->dest = value;
	else if (opt->type == ARG_INT)
		return (apply_int(args, opt, value));
	else if (opt->type == ARG_CALLBACK || opt->type == ARG_ACTION)
		return (run_callback(args, opt, value));
	else if (opt->type == ARG_HELP || opt->type == ARG_USAGE)
	{
		if (opt->type == ARG_HELP)
			ft_args_print_help(args, STDOUT_FILENO);
		else
			ft_args_print_usage(args, STDOUT_FILENO);
		args->status = ARGS_EXIT;
	}
	return (0);
}
