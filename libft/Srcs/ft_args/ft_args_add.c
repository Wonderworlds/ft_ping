#include "ft_args_internal.h"

static int	add_error(t_args *args, const t_opt *opt, const char *message)
{
	if (opt->long_name)
		ft_fprintf(STDERR_FILENO, "ft_args: --%s: %s\n", opt->long_name,
			message);
	else
		ft_fprintf(STDERR_FILENO, "ft_args: -%c: %s\n", opt->short_name,
			message);
	args->status = ARGS_ERROR;
	return (-1);
}

static int	check_shape(t_args *args, const t_opt *opt)
{
	if (!opt->short_name && !opt->long_name)
		return (add_error(args, opt, "option has no name"));
	if (opt->short_name == '-' || opt->short_name == '=')
		return (add_error(args, opt, "invalid short name"));
	if (opt->type <= ARG_END || opt->type > ARG_USAGE)
		return (add_error(args, opt, "invalid type"));
	if (opt->type <= ARG_STR && !opt->dest)
		return (add_error(args, opt, "dest is NULL"));
	if ((opt->type == ARG_CALLBACK || opt->type == ARG_ACTION) && !opt->cb)
		return (add_error(args, opt, "cb is NULL"));
	if (opt->type == ARG_INT && opt->min > opt->max)
		return (add_error(args, opt, "min is greater than max"));
	return (0);
}

static int	check_unique(t_args *args, const t_opt *opt)
{
	t_opt	*found;
	size_t	len;
	int		ambiguous;

	if (opt->short_name && ft_args_find_short(args, opt->short_name))
		return (add_error(args, opt, "short name already used"));
	if (opt->long_name)
	{
		len = ft_strlen(opt->long_name);
		found = ft_args_find_long(args, opt->long_name, len, &ambiguous);
		if (found && found->long_name[len] == '\0')
			return (add_error(args, opt, "long name already used"));
	}
	if (args->count >= ARGS_MAX_OPTS)
		return (add_error(args, opt, "too many options (ARGS_MAX_OPTS)"));
	return (0);
}

/*
** Adds one option. Returns 0, or -1 when the option is invalid: the error
** is printed and the parser stays in ARGS_ERROR, so ft_args_parse fails.
*/
int	ft_args_add(t_args *args, t_opt opt)
{
	if (args->status == ARGS_ERROR)
		return (-1);
	if (check_shape(args, &opt) || check_unique(args, &opt))
		return (-1);
	args->opts[args->count] = opt;
	args->count++;
	return (0);
}

/*
** Adds every option of a table ended by an ARG_END entry ({0}).
*/
int	ft_args_load(t_args *args, const t_opt *opts)
{
	int	i;

	i = 0;
	while (opts[i].type != ARG_END)
	{
		if (ft_args_add(args, opts[i]) == -1)
			return (-1);
		i++;
	}
	return (0);
}
