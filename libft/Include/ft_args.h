#ifndef FT_ARGS_H
# define FT_ARGS_H

# include <stddef.h>

# define ARGS_MAX_OPTS 64
# define ARGS_WIDTH 79
# define ARGS_DOC_COL 29
# define ARGS_WORD_MAX 128

/*
** Result of ft_args_parse:
**   ARGS_OK    parsing succeeded, the program can run
**   ARGS_EXIT  --help or --usage was printed, exit with success
**   ARGS_ERROR an error was printed on stderr, exit with failure
*/
typedef enum e_args_status
{
	ARGS_OK,
	ARGS_EXIT,
	ARGS_ERROR
}	t_args_status;

/*
** Option kinds. dest is the variable the option writes into:
**   ARG_FLAG     int *          set to 1
**   ARG_COUNT    int *          incremented (-vvv)
**   ARG_INT      int *          number within [min, max] (0, 0 = int range)
**   ARG_STR      const char **  points to the value inside argv
**   ARG_CALLBACK cb(args, value, dest), takes a value
**   ARG_ACTION   cb(args, NULL, dest), takes no value
**   ARG_HELP     prints the help on stdout, parse returns ARGS_EXIT
**   ARG_USAGE    prints the usage on stdout, parse returns ARGS_EXIT
** ARG_END (0) ends a table given to ft_args_load.
*/
typedef enum e_opt_type
{
	ARG_END,
	ARG_FLAG,
	ARG_COUNT,
	ARG_INT,
	ARG_STR,
	ARG_CALLBACK,
	ARG_ACTION,
	ARG_HELP,
	ARG_USAGE
}	t_opt_type;

typedef struct s_args	t_args;

/*
** A callback returns 0 on success. On failure it reports the problem with
** ft_args_error (or ft_args_usage_error) and returns a non zero value.
** It may also set args->status to ARGS_EXIT to stop parsing cleanly.
*/
typedef int				(*t_opt_cb)(t_args *args, const char *value,
							void *dest);

/*
** One option. Fields, in order (all 9 must be given when not using
** designated initializers, or -Wextra complains):
**   short_name  'v', or 0 for a long only option
**   long_name   "verbose", or NULL for a short only option
**   type        see t_opt_type
**   dest        where the value is stored
**   min, max    bounds for ARG_INT (0, 0 means no bounds)
**   metavar     name of the value in the help ("NUM"), NULL gives "ARG"
**   help        description shown by --help
**   cb          callback for ARG_CALLBACK and ARG_ACTION
*/
typedef struct s_opt
{
	char		short_name;
	const char	*long_name;
	t_opt_type	type;
	void		*dest;
	long		min;
	long		max;
	const char	*metavar;
	const char	*help;
	t_opt_cb	cb;
}	t_opt;

/*
** Parser state. No memory is allocated: the options live in a fixed
** array and the operands are pointers inside argv.
*/
struct s_args
{
	const char		*prog;
	const char		*operands;
	const char		*doc;
	t_opt			opts[ARGS_MAX_OPTS];
	int				count;
	int				min_pos;
	int				max_pos;
	const char		*missing;
	char			**pos;
	int				npos;
	t_args_status	status;
};

/* Setup */
void			ft_args_init(t_args *args, const char *prog,
					const char *operands, const char *doc);
int				ft_args_add(t_args *args, t_opt opt);
int				ft_args_load(t_args *args, const t_opt *opts);
void			ft_args_set_operands(t_args *args, int min, int max,
					const char *missing);

/* Parsing and results */
t_args_status	ft_args_parse(t_args *args, int argc, char **argv);
t_args_status	ft_args_status(const t_args *args);
char			**ft_args_get(const t_args *args, int *count);

/* Output */
void			ft_args_print_help(const t_args *args, int fd);
void			ft_args_print_usage(const t_args *args, int fd);
void			ft_args_print_try(const t_args *args);
int				ft_args_error(t_args *args, const char *format, ...);
int				ft_args_usage_error(t_args *args, const char *format, ...);

#endif
