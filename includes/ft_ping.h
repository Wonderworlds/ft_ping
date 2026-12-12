#ifndef FT_PING_H
# define FT_PING_H

# include <errno.h>
# include <getopt.h>
# include <limits.h>
# include <math.h>
# include <string.h>
# include <sysexits.h>
# include <netdb.h>
# include <signal.h>
# include <stdlib.h>
# include <arpa/inet.h>
# include <netinet/in.h>
# include <netinet/ip_icmp.h>
# include <sys/select.h>
# include <sys/socket.h>
# include <sys/time.h>

# include "libft.h"
# include "ft_log.h"

# define OPT_HELP 256
# define OPT_USAGE 257
# define OPT_TTL 258
# define DATA_SIZE 56
# define BUFFER_SIZE 1500
# define INTERVAL_US 1000000L

typedef enum e_parse
{
	PARSE_OK,
	PARSE_EXIT,
	PARSE_ERROR
}	t_parse;

typedef struct s_stats
{
	int		transmitted;
	int		received;
	long	min_us;
	long	max_us;
	double	sum_us;
	double	sum_square;
}	t_stats;

typedef struct s_ping
{
	int			verbose;
	int			host_count;
	char		**hosts;
	int			fd;
	uint16_t	id;
	uint16_t	sequence;
	t_stats		stats;
	int			ttl;
	int			tos;
	int			dont_route;
	int			timeout;
	int			preload;
}	t_ping;

typedef struct s_packet
{
	struct icmphdr	header;
	uint8_t			data[DATA_SIZE];
}	t_packet;

typedef struct s_reply
{
	struct in_addr	source;
	size_t			size;
	uint16_t		sequence;
	uint8_t			ttl;
	long			rtt_us;
}	t_reply;

t_parse	parse_args(int argc, char **argv, t_ping *ping);
void	print_help(void);
void	print_usage(void);
t_parse	usage_error(void);
int		open_socket(const t_ping *ping);
int		send_echo(t_ping *ping, const struct sockaddr_in *address);
int		resolve_destination(const char *host, struct sockaddr_in *address);
int		recv_reply(const t_ping *ping, t_reply *reply);
void		print_ms(long us);
void		print_header(const char *host, const struct sockaddr_in *address,
				const t_ping *ping);
void		print_reply(const t_reply *reply);
long		elapsed_us(const void *since);
int			run_loop(t_ping *ping, const struct sockaddr_in *address);
void		update_stats(t_stats *stats, long rtt_us);
void		print_stats(const char *host, const t_stats *stats);
void		print_hex(unsigned int value, int width);
void		handle_error(const t_ping *ping, const uint8_t *buffer,
				size_t size);
t_parse		handle_value(int option, t_ping *ping);

#endif
