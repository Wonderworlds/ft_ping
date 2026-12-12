#include "ft_ping.h"

void	print_ms(long us)
{
	int	fraction;

	fraction = us % 1000;
	ft_printf("%d.%d%d%d", (int)(us / 1000), fraction / 100,
		fraction / 10 % 10, fraction % 10);
}

void	print_hex(unsigned int value, int width)
{
	const char	*digits;

	digits = "0123456789abcdef";
	while (width > 0)
	{
		width--;
		ft_printf("%c", digits[value >> (width * 4) & 0xF]);
	}
}

void	print_header(const char *host, const struct sockaddr_in *address,
		const t_ping *ping)
{
	ft_printf("PING %s (%s): %d data bytes", host,
		inet_ntoa(address->sin_addr), DATA_SIZE);
	if (ping->verbose)
	{
		ft_printf(", id 0x");
		print_hex(ping->id, 4);
		ft_printf(" = %u", ping->id);
	}
	ft_printf("\n");
}

void	print_reply(const t_reply *reply)
{
	ft_printf("%d bytes from %s: icmp_seq=%u ttl=%u time=", (int)reply->size,
		inet_ntoa(reply->source), reply->sequence, reply->ttl);
	print_ms(reply->rtt_us);
	ft_printf(" ms\n");
}
