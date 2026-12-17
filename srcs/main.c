#include "ft_ping.h"

static int	run(t_ping *ping)
{
	struct sockaddr_in	address;
	int					index;
	int					status;

	index = 0;
	status = 0;
	while (index < ping->host_count)
	{
		if (resolve_destination(ping->hosts[index], &address) == -1)
			return (1);
		ping->sequence = 0;
		ping->stats = (t_stats){0};
		print_header(ping->hosts[index], &address, ping);
		if (run_loop(ping, &address) == -1)
			return (1);
		print_stats(ping->hosts[index], &ping->stats);
		if (ping->stats.received == 0)
			status = 1;
		index++;
	}
	return (status);
}

int	main(int argc, char **argv)
{
	t_ping			ping;
	t_args_status	result;
	int				status;

	ping = (t_ping){0};
	ping.tos = -1;
	result = parse_args(argc, argv, &ping);
	if (result == ARGS_EXIT)
		return (0);
	if (result == ARGS_ERROR)
		return (EX_USAGE);
	ping.fd = open_socket(&ping);
	if (ping.fd == -1)
		return (1);
	ping.id = getpid() & 0xFFFF;
	status = run(&ping);
	close(ping.fd);
	return (status);
}
