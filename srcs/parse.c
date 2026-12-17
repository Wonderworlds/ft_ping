#include "ft_ping.h"

static int	load_options(t_args *args, t_ping *ping)
{
	const t_opt	options[] = {
	{'r', "ignore-routing", ARG_FLAG, &ping->dont_route, 0, 0, NULL,
		"send directly to a host on an attached network", NULL},
	{0, "ttl", ARG_INT, &ping->ttl, 1, 255, "N",
		"specify N as time-to-live", NULL},
	{'T', "tos", ARG_INT, &ping->tos, 0, 255, "NUM",
		"set type of service (TOS) to NUM", NULL},
	{'v', "verbose", ARG_FLAG, &ping->verbose, 0, 0, NULL,
		"verbose output", NULL},
	{'w', "timeout", ARG_INT, &ping->timeout, 1, INT_MAX, "N",
		"stop after N seconds", NULL},
	{'l', "preload", ARG_INT, &ping->preload, 0, INT_MAX, "NUMBER",
		"send NUMBER packets as fast as possible before falling into normal "
		"mode of behavior (root only)", NULL},
	{'?', "help", ARG_HELP, NULL, 0, 0, NULL, "give this help list", NULL},
	{0, "usage", ARG_USAGE, NULL, 0, 0, NULL,
		"give a short usage message", NULL},
	{0}};

	return (ft_args_load(args, options));
}

t_args_status	parse_args(int argc, char **argv, t_ping *ping)
{
	t_args	args;

	ft_args_init(&args, "ft_ping", "HOST ...",
		"Send ICMP ECHO_REQUEST packets to network hosts.");
	load_options(&args, ping);
	ft_args_set_operands(&args, 1, -1, "missing host operand");
	if (ft_args_parse(&args, argc, argv) != ARGS_OK)
		return (ft_args_status(&args));
	ping->hosts = ft_args_get(&args, &ping->host_count);
	LOG_DEBUG("verbose=%d host_count=%d", ping->verbose, ping->host_count);
	return (ARGS_OK);
}
