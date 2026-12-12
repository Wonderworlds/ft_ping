#include "ft_ping.h"

void	update_stats(t_stats *stats, long rtt_us)
{
	if (stats->received == 0 || rtt_us < stats->min_us)
		stats->min_us = rtt_us;
	if (rtt_us > stats->max_us)
		stats->max_us = rtt_us;
	stats->sum_us += rtt_us;
	stats->sum_square += (double)rtt_us * rtt_us;
	stats->received++;
}

static void	print_round_trip(const t_stats *stats)
{
	double	average;
	double	variance;

	average = stats->sum_us / stats->received;
	variance = stats->sum_square / stats->received - average * average;
	if (variance < 0)
		variance = 0;
	ft_printf("round-trip min/avg/max/stddev = ");
	print_ms(stats->min_us);
	ft_printf("/");
	print_ms((long)(average + 0.5));
	ft_printf("/");
	print_ms(stats->max_us);
	ft_printf("/");
	print_ms((long)(sqrt(variance) + 0.5));
	ft_printf(" ms\n");
}

void	print_stats(const char *host, const t_stats *stats)
{
	int	loss;

	loss = 0;
	if (stats->transmitted > 0)
		loss = (stats->transmitted - stats->received) * 100
			/ stats->transmitted;
	ft_printf("--- %s ping statistics ---\n", host);
	ft_printf("%d packets transmitted, %d packets received, %d%% packet loss\n",
		stats->transmitted, stats->received, loss);
	if (stats->received > 0)
		print_round_trip(stats);
}
