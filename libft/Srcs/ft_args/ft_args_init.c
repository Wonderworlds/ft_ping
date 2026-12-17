#include "ft_args_internal.h"

/*
** Prepares an empty parser. prog may be NULL: the name is then taken from
** argv[0] by ft_args_parse. operands describes the non option arguments in
** the help ("HOST ..."), doc is the one line description of the program.
*/
void	ft_args_init(t_args *args, const char *prog, const char *operands,
		const char *doc)
{
	ft_bzero(args, sizeof(*args));
	args->prog = prog;
	args->operands = operands;
	args->doc = doc;
	args->max_pos = -1;
	args->status = ARGS_OK;
}

t_args_status	ft_args_status(const t_args *args)
{
	return (args->status);
}

const char	*ft_args_prog(const t_args *args)
{
	if (args->prog)
		return (args->prog);
	return ("program");
}

void	ft_args_set_prog(t_args *args, int argc, char **argv)
{
	const char	*slash;

	if (args->prog)
		return ;
	if (argc < 1 || !argv[0])
		return ;
	slash = ft_strrchr(argv[0], '/');
	if (slash)
		args->prog = slash + 1;
	else
		args->prog = argv[0];
}
