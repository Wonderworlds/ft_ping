#include "ft_args_internal.h"

int	ft_args_takes_value(const t_opt *opt)
{
	return (opt->type == ARG_INT || opt->type == ARG_STR
		|| opt->type == ARG_CALLBACK);
}

const char	*ft_args_metavar(const t_opt *opt)
{
	if (opt->metavar)
		return (opt->metavar);
	return ("ARG");
}

t_opt	*ft_args_find_short(const t_args *args, char c)
{
	int	i;

	i = 0;
	while (i < args->count)
	{
		if (c && args->opts[i].short_name == c)
			return ((t_opt *)&args->opts[i]);
		i++;
	}
	return (NULL);
}

/*
** Finds a long option by its exact name, or by a prefix shared with no
** other option (--verb for --verbose). *ambiguous is set to 1 when the
** prefix matches several options.
*/
t_opt	*ft_args_find_long(const t_args *args, const char *name, size_t len,
		int *ambiguous)
{
	const t_opt	*found;
	const char	*long_name;
	int			i;

	*ambiguous = 0;
	found = NULL;
	i = -1;
	while (++i < args->count)
	{
		long_name = args->opts[i].long_name;
		if (!long_name || ft_strncmp(long_name, name, len) != 0)
			continue ;
		if (long_name[len] == '\0')
			return ((t_opt *)&args->opts[i]);
		if (found)
			*ambiguous = 1;
		found = &args->opts[i];
	}
	if (*ambiguous)
		return (NULL);
	return ((t_opt *)found);
}

const t_opt	*ft_args_find_type(const t_args *args, t_opt_type type)
{
	int	i;

	i = 0;
	while (i < args->count)
	{
		if (args->opts[i].type == type)
			return (&args->opts[i]);
		i++;
	}
	return (NULL);
}
