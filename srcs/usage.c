#include "ft_ping.h"

void	print_help(void)
{
	ft_printf("Usage: ft_ping [OPTION...] HOST ...\n");
	ft_printf("Send ICMP ECHO_REQUEST packets to network hosts.\n\n");
	ft_printf("      --ttl=N                specify N as time-to-live\n");
	ft_printf("  -T, --tos=NUM              set type of service (TOS) to NUM\n");
	ft_printf("  -v, --verbose              verbose output\n");
	ft_printf("  -?, --help                 give this help list\n");
	ft_printf("      --usage                give a short usage message\n");
}

void	print_usage(void)
{
	ft_printf("Usage: ft_ping [-v?] [-T NUM] [--ttl=N] [--tos=NUM] [--verbose] [--help] [--usage] HOST ...\n");
}

t_parse	usage_error(void)
{
	ft_fprintf(STDERR_FILENO, "Try 'ft_ping --help' or 'ft_ping --usage'");
	ft_fprintf(STDERR_FILENO, " for more information.\n");
	return (PARSE_ERROR);
}
