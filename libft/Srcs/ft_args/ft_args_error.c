#include "ft_args_internal.h"

static int	put_error(t_args *args, const char *format, va_list *ap)
{
	ft_fprintf(STDERR_FILENO, "%s: ", ft_args_prog(args));
	ft_vfprintf(STDERR_FILENO, format, ap);
	ft_fprintf(STDERR_FILENO, "\n");
	args->status = ARGS_ERROR;
	return (-1);
}

/*
** Prints "prog: message" on stderr and sets the status to ARGS_ERROR.
** Returns -1, so a callback can end with return (ft_args_error(...)).
*/
int	ft_args_error(t_args *args, const char *format, ...)
{
	va_list	ap;

	va_start(ap, format);
	put_error(args, format, &ap);
	va_end(ap);
	return (-1);
}

/*
** Same as ft_args_error, then prints the "Try '... --help'" line.
*/
int	ft_args_usage_error(t_args *args, const char *format, ...)
{
	va_list	ap;

	va_start(ap, format);
	put_error(args, format, &ap);
	va_end(ap);
	ft_args_print_try(args);
	return (-1);
}

static void	put_ref(const t_args *args, const t_opt *opt)
{
	if (opt->long_name)
		ft_fprintf(STDERR_FILENO, "'%s --%s'", ft_args_prog(args),
			opt->long_name);
	else
		ft_fprintf(STDERR_FILENO, "'%s -%c'", ft_args_prog(args),
			opt->short_name);
}

/*
** "Try 'prog --help' or 'prog --usage' for more information.", naming
** only the help and usage options that exist.
*/
void	ft_args_print_try(const t_args *args)
{
	const t_opt	*help;
	const t_opt	*usage;

	help = ft_args_find_type(args, ARG_HELP);
	usage = ft_args_find_type(args, ARG_USAGE);
	if (!help && !usage)
		return ;
	ft_fprintf(STDERR_FILENO, "Try ");
	if (help)
		put_ref(args, help);
	if (help && usage)
		ft_fprintf(STDERR_FILENO, " or ");
	if (usage)
		put_ref(args, usage);
	ft_fprintf(STDERR_FILENO, " for more information.\n");
}
