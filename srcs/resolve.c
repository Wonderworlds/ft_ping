#include "ft_ping.h"

int	resolve_destination(const char *host, struct sockaddr_in *address)
{
	struct addrinfo	hints;
	struct addrinfo	*result;
	int				status;

	ft_bzero(&hints, sizeof(hints));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_RAW;
	hints.ai_protocol = IPPROTO_ICMP;
	status = getaddrinfo(host, NULL, &hints, &result);
	if (status != 0)
	{
		LOG_DEBUG("getaddrinfo(%s): %s", host, gai_strerror(status));
		ft_fprintf(STDERR_FILENO, "ft_ping: unknown host\n");
		return (-1);
	}
	ft_memcpy(address, result->ai_addr, sizeof(*address));
	freeaddrinfo(result);
	LOG_DEBUG("%s resolved to %s", host, inet_ntoa(address->sin_addr));
	return (0);
}
