#include "ft_args_internal.h"

/*
** [-rv?]: every short option without value.
*/
static void	usage_flags(const t_args *args, t_args_line *line)
{
	char	word[ARGS_MAX_OPTS + 4];
	int		len;
	int		i;

	word[0] = '[';
	word[1] = '-';
	len = 2;
	i = -1;
	while (++i < args->count)
	{
		if (args->opts[i].short_name && !ft_args_takes_value(&args->opts[i]))
		{
			word[len] = args->opts[i].short_name;
			len++;
		}
	}
	word[len] = ']';
	if (len > 2)
		ft_args_word(line, word, len + 1);
}

/*
** [-T NUM]: every short option with a value.
*/
static void	usage_short_values(const t_args *args, t_args_line *line)
{
	char		word[ARGS_WORD_MAX];
	const t_opt	*opt;
	int			i;

	i = -1;
	while (++i < args->count)
	{
		opt = &args->opts[i];
		if (!opt->short_name || !ft_args_takes_value(opt))
			continue ;
		ft_strlcpy(word, "[-x ", ARGS_WORD_MAX);
		word[2] = opt->short_name;
		ft_strlcat(word, ft_args_metavar(opt), ARGS_WORD_MAX);
		ft_strlcat(word, "]", ARGS_WORD_MAX);
		ft_args_word(line, word, ft_strlen(word));
	}
}

/*
** [--verbose] [--tos=NUM]: every long option.
*/
static void	usage_long(const t_args *args, t_args_line *line)
{
	char		word[ARGS_WORD_MAX];
	const t_opt	*opt;
	int			i;

	i = -1;
	while (++i < args->count)
	{
		opt = &args->opts[i];
		if (!opt->long_name)
			continue ;
		ft_strlcpy(word, "[--", ARGS_WORD_MAX);
		ft_strlcat(word, opt->long_name, ARGS_WORD_MAX);
		if (ft_args_takes_value(opt))
		{
			ft_strlcat(word, "=", ARGS_WORD_MAX);
			ft_strlcat(word, ft_args_metavar(opt), ARGS_WORD_MAX);
		}
		ft_strlcat(word, "]", ARGS_WORD_MAX);
		ft_args_word(line, word, ft_strlen(word));
	}
}

/*
** Usage: prog [-rv?] [-T NUM] [--verbose] [--tos=NUM] OPERANDS
*/
void	ft_args_print_usage(const t_args *args, int fd)
{
	t_args_line	line;
	const char	*prog;

	prog = ft_args_prog(args);
	ft_args_line_init(&line, fd, 8 + ft_strlen(prog));
	ft_args_put(&line, "Usage: ", 7);
	ft_args_put(&line, prog, ft_strlen(prog));
	usage_flags(args, &line);
	usage_short_values(args, &line);
	usage_long(args, &line);
	if (args->operands)
		ft_args_word(&line, args->operands, ft_strlen(args->operands));
	ft_args_newline(&line);
}
