#include "ft_ping.h"

static volatile sig_atomic_t	g_stop;

static void	handle_sigint(int signal_number)
{
	(void)signal_number;
	g_stop = 1;
}

static int	wait_packet(t_ping *ping, long delay_us)
{
	struct timeval	timeout;
	fd_set			set;
	t_reply			reply;
	int				status;

	timeout.tv_sec = delay_us / INTERVAL_US;
	timeout.tv_usec = delay_us % INTERVAL_US;
	FD_ZERO(&set);
	FD_SET(ping->fd, &set);
	status = select(ping->fd + 1, &set, NULL, NULL, &timeout);
	if (status == -1 && errno != EINTR)
	{
		ft_fprintf(STDERR_FILENO, "ft_ping: select: %s\n", strerror(errno));
		return (-1);
	}
	if (status <= 0)
		return (0);
	status = recv_reply(ping, &reply);
	if (status == 1)
	{
		update_stats(&ping->stats, reply.rtt_us);
		print_reply(&reply);
	}
	return (status);
}

static int	send_timed(t_ping *ping, const struct sockaddr_in *address,
		struct timeval *last_send)
{
	gettimeofday(last_send, NULL);
	return (send_echo(ping, address));
}

static int	is_expired(const t_ping *ping, const struct timeval *start)
{
	return (ping->timeout > 0
		&& elapsed_us(start) >= ping->timeout * INTERVAL_US);
}

static int	send_preload(t_ping *ping, const struct sockaddr_in *address)
{
	int	count;

	count = 0;
	while (count < ping->preload && !g_stop)
	{
		if (send_echo(ping, address) == -1)
			return (-1);
		count++;
	}
	return (0);
}

int	run_loop(t_ping *ping, const struct sockaddr_in *address)
{
	struct timeval	start;
	struct timeval	last_send;
	long			delay_us;
	int				status;

	signal(SIGINT, handle_sigint);
	gettimeofday(&start, NULL);
	if (send_preload(ping, address) == -1)
		return (-1);
	status = send_timed(ping, address, &last_send);
	while (status != -1 && !g_stop)
	{
		delay_us = INTERVAL_US - elapsed_us(&last_send);
		if (delay_us > 0)
			status = wait_packet(ping, delay_us);
		else
		{
			status = send_timed(ping, address, &last_send);
			if (is_expired(ping, &start))
				break ;
		}
	}
	if (status == -1)
		return (-1);
	return (0);
}
