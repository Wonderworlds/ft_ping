#include "ft_ping.h"

static int	set_option(int fd, int level, int name, int value)
{
	if (setsockopt(fd, level, name, &value, sizeof(value)) == -1)
	{
		ft_fprintf(STDERR_FILENO, "ft_ping: setsockopt: %s\n", strerror(errno));
		return (-1);
	}
	return (0);
}

static int	configure_socket(int fd, const t_ping *ping)
{
	if (ping->ttl > 0 && set_option(fd, IPPROTO_IP, IP_TTL, ping->ttl) == -1)
		return (-1);
	if (ping->tos >= 0 && set_option(fd, IPPROTO_IP, IP_TOS, ping->tos) == -1)
		return (-1);
	if (ping->dont_route
		&& set_option(fd, SOL_SOCKET, SO_DONTROUTE, 1) == -1)
		return (-1);
	return (0);
}

int	open_socket(const t_ping *ping)
{
	int	fd;

	fd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
	if (fd == -1)
	{
		ft_fprintf(STDERR_FILENO, "ft_ping: socket: %s\n", strerror(errno));
		return (-1);
	}
	if (configure_socket(fd, ping) == -1)
	{
		close(fd);
		return (-1);
	}
	LOG_DEBUG("raw socket opened, fd=%d", fd);
	return (fd);
}
