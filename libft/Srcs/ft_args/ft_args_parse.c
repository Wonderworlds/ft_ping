#include "ft_args_internal.h"

/*
** -abc, -T5, -T 5. Returns the index of the next argument to read.
*/
static int	parse_short(t_args *args, char **argv, int i)
{
	const char	*arg;
	t_opt		*opt;
	int			j;

	arg = argv[i];
	j = 0;
	while (arg[++j] && args->status == ARGS_OK)
	{
		opt = ft_args_find_short(args, arg[j]);
		if (!opt)
			ft_args_usage_error(args, "invalid option -- '%c'", arg[j]);
		else if (!ft_args_takes_value(opt))
			ft_args_apply(args, opt, NULL);
		else if (arg[j + 1])
		{
			ft_args_apply(args, opt, arg + j + 1);
			return (i + 1);
		}
		else if (argv[i + 1])
		{
			ft_args_apply(args, opt, argv[i + 1]);
			return (i + 2);
		}
		else
			ft_args_usage_error(args,
				"option requires an argument -- '%c'", arg[j]);
	}
	return (i + 1);
}

/*
** Value of a long option: after '=' or in the next argument. argv[0] is
** the option itself. Returns how many arguments were used.
*/
static int	long_value(t_args *args, const t_opt *opt, const char *equal,
		char **argv)
{
	if (!ft_args_takes_value(opt))
	{
		if (*equal)
			ft_args_usage_error(args, "option '--%s' doesn't allow an argument",
				opt->long_name);
		else
			ft_args_apply(args, opt, NULL);
		return (1);
	}
	if (*equal)
		ft_args_apply(args, opt, equal + 1);
	else if (argv[1])
	{
		ft_args_apply(args, opt, argv[1]);
		return (2);
	}
	else
		ft_args_usage_error(args, "option '--%s' requires an argument",
			opt->long_name);
	return (1);
}

/*
** --name, --name=value, --name value, or a unique prefix of name.
*/
static int	parse_long(t_args *args, char **argv, int i)
{
	const char	*name;
	const char	*equal;
	t_opt		*opt;
	int			ambiguous;

	name = argv[i] + 2;
	equal = ft_strchr(name, '=');
	if (!equal)
		equal = name + ft_strlen(name);
	opt = ft_args_find_long(args, name, equal - name, &ambiguous);
	if (opt)
		return (i + long_value(args, opt, equal, argv + i));
	if (ambiguous)
		ft_args_usage_error(args, "option '%s' is ambiguous", argv[i]);
	else
		ft_args_usage_error(args, "unrecognized option '%s'", argv[i]);
	return (i + 1);
}

static int	parse_one(t_args *args, char **argv, int i, int *options_end)
{
	if (*options_end || argv[i][0] != '-' || argv[i][1] == '\0')
	{
		args->pos[args->npos] = argv[i];
		args->npos++;
	}
	else if (argv[i][1] == '-' && argv[i][2] == '\0')
		*options_end = 1;
	else if (argv[i][1] == '-')
		return (parse_long(args, argv, i));
	else
		return (parse_short(args, argv, i));
	return (i + 1);
}

/*
** Reads every argument. Options and operands can be mixed, "--" ends the
** options and "-" is an operand. The operands are moved to the start of
** argv (argv[1], argv[2], ...) and followed by NULL, like GNU getopt
** reorders argv. Get them with ft_args_get.
*/
t_args_status	ft_args_parse(t_args *args, int argc, char **argv)
{
	int	i;
	int	options_end;

	ft_args_set_prog(args, argc, argv);
	if (args->status != ARGS_OK || argc < 1)
		return (args->status);
	args->pos = argv + 1;
	args->npos = 0;
	options_end = 0;
	i = 1;
	while (i < argc && args->status == ARGS_OK)
		i = parse_one(args, argv, i, &options_end);
	if (args->status == ARGS_OK)
		ft_args_check_operands(args);
	return (args->status);
}
