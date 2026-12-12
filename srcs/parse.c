#include "ft_ping.h"

static t_parse	missing_argument(char **argv)
{
	if (optopt > 0 && optopt < OPT_HELP)
		ft_fprintf(STDERR_FILENO,
			"ft_ping: option requires an argument -- '%c'\n", optopt);
	else
		ft_fprintf(STDERR_FILENO, "ft_ping: option '%s' requires an argument\n",
			argv[optind - 1]);
	return (usage_error());
}

static t_parse	invalid_option(char **argv)
{
	if (optopt > 0 && optopt < OPT_HELP)
		ft_fprintf(STDERR_FILENO, "ft_ping: invalid option -- '%c'\n", optopt);
	else
		ft_fprintf(STDERR_FILENO, "ft_ping: unrecognized option '%s'\n",
			argv[optind - 1]);
	return (usage_error());
}

static t_parse	handle_option(int option, char **argv, t_ping *ping)
{
	if (option == 'v')
		ping->verbose = 1;
	else if (option == 'r')
		ping->dont_route = 1;
	else if (option == 'T' || option == 'w' || option == 'l'
		|| option == OPT_TTL)
		return (handle_value(option, ping));
	else if (option == ':')
		return (missing_argument(argv));
	else if (option == OPT_HELP || (option == '?' && optopt == '?'))
	{
		print_help();
		return (PARSE_EXIT);
	}
	else if (option == OPT_USAGE)
	{
		print_usage();
		return (PARSE_EXIT);
	}
	else
		return (invalid_option(argv));
	return (PARSE_OK);
}

static t_parse	parse_options(int argc, char **argv, t_ping *ping)
{
	static const struct option	long_options[] = {
	{"verbose", no_argument, NULL, 'v'},
	{"ignore-routing", no_argument, NULL, 'r'},
	{"ttl", required_argument, NULL, OPT_TTL},
	{"tos", required_argument, NULL, 'T'},
	{"timeout", required_argument, NULL, 'w'},
	{"preload", required_argument, NULL, 'l'},
	{"help", no_argument, NULL, OPT_HELP},
	{"usage", no_argument, NULL, OPT_USAGE},
	{NULL, 0, NULL, 0}};
	int							option;
	t_parse						result;

	opterr = 0;
	result = PARSE_OK;
	while (result == PARSE_OK)
	{
		option = getopt_long(argc, argv, ":vrT:w:l:", long_options, NULL);
		if (option == -1)
			break ;
		result = handle_option(option, argv, ping);
	}
	return (result);
}

t_parse	parse_args(int argc, char **argv, t_ping *ping)
{
	t_parse	result;

	result = parse_options(argc, argv, ping);
	if (result != PARSE_OK)
		return (result);
	if (optind == argc)
	{
		ft_fprintf(STDERR_FILENO, "ft_ping: missing host operand\n");
		return (usage_error());
	}
	ping->hosts = argv + optind;
	ping->host_count = argc - optind;
	LOG_DEBUG("verbose=%d host_count=%d", ping->verbose, ping->host_count);
	return (PARSE_OK);
}
