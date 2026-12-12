#ifndef FT_PING_H
# define FT_PING_H

# include <getopt.h>
# include <sysexits.h>

# include "libft.h"
# include "ft_log.h"

# define OPT_HELP 256
# define OPT_USAGE 257

typedef enum e_parse
{
	PARSE_OK,
	PARSE_EXIT,
	PARSE_ERROR
}	t_parse;

typedef struct s_ping
{
	int		verbose;
	int		host_count;
	char	**hosts;
}	t_ping;

t_parse	parse_args(int argc, char **argv, t_ping *ping);
void	print_help(void);
void	print_usage(void);
t_parse	usage_error(void);

#endif
