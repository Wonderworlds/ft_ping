#include "ft_ping.h"

static void	build_packet(t_packet *packet, const t_ping *ping)
{
	struct timeval	now;

	ft_bzero(packet, sizeof(*packet));
	packet->header.type = ICMP_ECHO;
	packet->header.un.echo.id = htons(ping->id);
	packet->header.un.echo.sequence = htons(ping->sequence);
	gettimeofday(&now, NULL);
	ft_memcpy(packet->data, &now, sizeof(now));
	packet->header.checksum = ft_checksum(packet, sizeof(*packet));
}

int	send_echo(t_ping *ping, const struct sockaddr_in *address)
{
	t_packet	packet;

	build_packet(&packet, ping);
	if (sendto(ping->fd, &packet, sizeof(packet), 0,
			(const struct sockaddr *)address, sizeof(*address)) == -1)
	{
		ft_fprintf(STDERR_FILENO, "ft_ping: sending packet: %s\n",
			strerror(errno));
		return (-1);
	}
	LOG_DEBUG("echo request sent, id=%u seq=%u", ping->id, ping->sequence);
	ping->sequence++;
	ping->stats.transmitted++;
	return (0);
}
