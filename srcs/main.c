#include "ft_ping.h"

int	main(int argc, char **argv)
{
	t_ping	ping;
	t_parse	result;

	ping = (t_ping){0};
	result = parse_args(argc, argv, &ping);
	if (result == PARSE_EXIT)
		return (0);
	if (result == PARSE_ERROR)
		return (EX_USAGE);
	return (0);
}
