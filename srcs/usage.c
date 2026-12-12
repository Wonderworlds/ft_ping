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
	ft_printf("  -l, --preload=NUMBER       send NUMBER packets as fast as");
	ft_printf(" possible before\n                             falling into");
	ft_printf(" normal mode of behavior (root only)\n");
	ft_printf("  -?, --help                 give this help list\n");
	ft_printf("      --usage                give a short usage message\n");
}

void	print_usage(void)
{
	ft_printf("Usage: ft_ping [-rv?] [-l NUMBER] [-T NUM] [-w N]");
	ft_printf(" [--ignore-routing]\n            [--ttl=N] [--tos=NUM]");
	ft_printf(" [--verbose] [--timeout=N] [--preload=NUMBER]\n");
	ft_printf("            [--help] [--usage] HOST ...\n");
}

t_parse	usage_error(void)
{
	ft_fprintf(STDERR_FILENO, "Try 'ft_ping --help' or 'ft_ping --usage'");
	ft_fprintf(STDERR_FILENO, " for more information.\n");
	return (PARSE_ERROR);
}
