#ifndef FT_ARGS_INTERNAL_H
# define FT_ARGS_INTERNAL_H

# include "libft.h"

/*
** Writes text on fd and wraps words at ARGS_WIDTH columns, continuing
** wrapped lines at column indent.
*/
typedef struct s_args_line
{
	int	fd;
	int	col;
	int	indent;
	int	fresh;
}	t_args_line;

const char	*ft_args_prog(const t_args *args);
void		ft_args_set_prog(t_args *args, int argc, char **argv);
int			ft_args_apply(t_args *args, const t_opt *opt, const char *value);
void		ft_args_check_operands(t_args *args);
int			ft_args_to_long(const char *str, long *out, const char **end);

int			ft_args_takes_value(const t_opt *opt);
const char	*ft_args_metavar(const t_opt *opt);
t_opt		*ft_args_find_short(const t_args *args, char c);
t_opt		*ft_args_find_long(const t_args *args, const char *name,
				size_t len, int *ambiguous);
const t_opt	*ft_args_find_type(const t_args *args, t_opt_type type);

void		ft_args_line_init(t_args_line *line, int fd, int indent);
void		ft_args_newline(t_args_line *line);
void		ft_args_pad(t_args_line *line, int col);
void		ft_args_put(t_args_line *line, const char *str, size_t len);
void		ft_args_word(t_args_line *line, const char *word, size_t len);

#endif
