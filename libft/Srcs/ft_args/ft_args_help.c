#include "ft_args_internal.h"

static void	put_text(t_args_line *line, const char *text)
{
	size_t	len;

	while (*text)
	{
		while (*text == ' ')
			text++;
		len = 0;
		while (text[len] && text[len] != ' ')
			len++;
		if (len)
			ft_args_word(line, text, len);
		text += len;
	}
}

/*
** "  -T, --tos=NUM", "      --ttl=N" or "  -c NUM".
*/
static void	put_names(t_args_line *line, const t_opt *opt)
{
	const char	*metavar;

	ft_args_pad(line, 2);
	if (opt->short_name)
	{
		ft_args_put(line, "-", 1);
		ft_args_put(line, &opt->short_name, 1);
		if (opt->long_name)
			ft_args_put(line, ", ", 2);
	}
	else
		ft_args_put(line, "    ", 4);
	if (opt->long_name)
		ft_args_put(line, "--", 2);
	if (opt->long_name)
		ft_args_put(line, opt->long_name, ft_strlen(opt->long_name));
	if (!ft_args_takes_value(opt))
		return ;
	metavar = ft_args_metavar(opt);
	if (opt->long_name)
		ft_args_put(line, "=", 1);
	else
		ft_args_put(line, " ", 1);
	ft_args_put(line, metavar, ft_strlen(metavar));
}

static void	put_option(t_args_line *line, const t_opt *opt)
{
	put_names(line, opt);
	if (opt->help && *opt->help)
	{
		if (line->col > ARGS_DOC_COL - 2)
			ft_args_newline(line);
		ft_args_pad(line, ARGS_DOC_COL);
		put_text(line, opt->help);
	}
	ft_args_newline(line);
}

/*
** Usage: prog [OPTION...] OPERANDS
** Doc.
**
**   -v, --verbose              help text, wrapped at ARGS_WIDTH columns
*/
void	ft_args_print_help(const t_args *args, int fd)
{
	t_args_line	line;
	int			i;

	ft_args_line_init(&line, fd, 0);
	ft_args_put(&line, "Usage: ", 7);
	ft_args_put(&line, ft_args_prog(args), ft_strlen(ft_args_prog(args)));
	ft_args_put(&line, " [OPTION...]", 12);
	if (args->operands)
		ft_args_word(&line, args->operands, ft_strlen(args->operands));
	ft_args_newline(&line);
	if (args->doc)
	{
		put_text(&line, args->doc);
		ft_args_newline(&line);
	}
	ft_args_newline(&line);
	line.indent = ARGS_DOC_COL;
	i = -1;
	while (++i < args->count)
		put_option(&line, &args->opts[i]);
}
