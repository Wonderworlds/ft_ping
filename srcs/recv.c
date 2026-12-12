#include "ft_ping.h"

long	elapsed_us(const void *since)
{
	struct timeval	sent;
	struct timeval	now;

	gettimeofday(&now, NULL);
	ft_memcpy(&sent, since, sizeof(sent));
	return ((now.tv_sec - sent.tv_sec) * 1000000L
		+ (now.tv_usec - sent.tv_usec));
}

static int	parse_reply(const uint8_t *buffer, size_t size, uint16_t id,
		t_reply *reply)
{
	struct iphdr	ip;
	struct icmphdr	icmp;
	size_t			offset;

	if (size < sizeof(ip))
		return (0);
	ft_memcpy(&ip, buffer, sizeof(ip));
	offset = ip.ihl * 4;
	if (size < offset + sizeof(icmp) + sizeof(struct timeval))
		return (0);
	ft_memcpy(&icmp, buffer + offset, sizeof(icmp));
	if (icmp.type != ICMP_ECHOREPLY || ntohs(icmp.un.echo.id) != id
		|| ft_checksum(buffer + offset, size - offset) != 0)
		return (0);
	reply->size = size - offset;
	reply->source.s_addr = ip.saddr;
	reply->sequence = ntohs(icmp.un.echo.sequence);
	reply->ttl = ip.ttl;
	reply->rtt_us = elapsed_us(buffer + offset + sizeof(icmp));
	return (1);
}

int	recv_reply(const t_ping *ping, t_reply *reply)
{
	uint8_t	buffer[BUFFER_SIZE];
	ssize_t	size;

	size = recv(ping->fd, buffer, sizeof(buffer), 0);
	if (size == -1)
	{
		ft_fprintf(STDERR_FILENO, "ft_ping: recv: %s\n", strerror(errno));
		return (-1);
	}
	if (!parse_reply(buffer, size, ping->id, reply))
	{
		LOG_DEBUG("not our reply, size=%d", (int)size);
		handle_error(ping, buffer, size);
		return (0);
	}
	LOG_DEBUG("reply seq=%u ttl=%u rtt=%d us", reply->sequence, reply->ttl,
		(int)reply->rtt_us);
	return (1);
}
