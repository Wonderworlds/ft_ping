#include "ft_ping.h"

int	open_socket(void)
{
	int	fd;

	fd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
	if (fd == -1)
	{
		ft_fprintf(STDERR_FILENO, "ft_ping: socket: %s\n", strerror(errno));
		return (-1);
	}
	LOG_DEBUG("raw socket opened, fd=%d", fd);
	return (fd);
}
