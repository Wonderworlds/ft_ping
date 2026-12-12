#include "ft_ping.h"

void	print_help(void)
{
	ft_printf("Usage: ft_ping [OPTION...] HOST ...\n");
	ft_printf("Send ICMP ECHO_REQUEST packets to network hosts.\n\n");
	ft_printf("  -r, --ignore-routing       send directly to a host on an");
	ft_printf(" attached network\n");
	ft_printf("      --ttl=N                specify N as time-to-live\n");
	ft_printf("  -T, --tos=NUM              set type of service (TOS) to NUM\n");
	ft_printf("  -v, --verbose              verbose output\n");
	ft_printf("  -w, --timeout=N            stop after N seconds\n");
	ft_printf("  -?, --help                 give this help list\n");
	ft_printf("      --usage                give a short usage message\n");
}

void	print_usage(void)
{
	ft_printf("Usage: ft_ping [-rv?] [-T NUM] [-w N] [--ignore-routing]");
	ft_printf(" [--ttl=N]\n            [--tos=NUM] [--verbose] [--timeout=N]");
	ft_printf(" [--help] [--usage]\n            HOST ...\n");
}

t_parse	usage_error(void)
{
	ft_fprintf(STDERR_FILENO, "Try 'ft_ping --help' or 'ft_ping --usage'");
	ft_fprintf(STDERR_FILENO, " for more information.\n");
	return (PARSE_ERROR);
}
