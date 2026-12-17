#include "ft_args_internal.h"

void	ft_args_line_init(t_args_line *line, int fd, int indent)
{
	line->fd = fd;
	line->col = 0;
	line->indent = indent;
	line->fresh = 1;
}

void	ft_args_newline(t_args_line *line)
{
	write(line->fd, "\n", 1);
	line->col = 0;
	line->fresh = 1;
}

/*
** Writes spaces up to column col. The next word starts right there.
*/
void	ft_args_pad(t_args_line *line, int col)
{
	while (line->col < col)
	{
		write(line->fd, " ", 1);
		line->col++;
	}
	line->fresh = 1;
}

void	ft_args_put(t_args_line *line, const char *str, size_t len)
{
	write(line->fd, str, len);
	line->col += len;
	line->fresh = 0;
}

/*
** Writes a word preceded by a space, or on a new line starting at the
** indent column when it does not fit in ARGS_WIDTH columns.
*/
void	ft_args_word(t_args_line *line, const char *word, size_t len)
{
	if (!line->fresh && line->col + 1 + (int)len > ARGS_WIDTH)
	{
		ft_args_newline(line);
		ft_args_pad(line, line->indent);
	}
	if (!line->fresh)
		ft_args_put(line, " ", 1);
	ft_args_put(line, word, len);
}
