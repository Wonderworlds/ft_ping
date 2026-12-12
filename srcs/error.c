#include "ft_ping.h"

static const char	*error_message(uint8_t type, uint8_t code)
{
	static const char *const	unreachable[] = {
		"Destination Net Unreachable", "Destination Host Unreachable",
		"Destination Protocol Unreachable", "Destination Port Unreachable",
		"Frag needed and DF set", "Source Route Failed"};

	if (type == ICMP_DEST_UNREACH && code <= ICMP_SR_FAILED)
		return (unreachable[code]);
	if (type == ICMP_TIME_EXCEEDED && code == ICMP_EXC_TTL)
		return ("Time to live exceeded");
	if (type == ICMP_TIME_EXCEEDED && code == ICMP_EXC_FRAGTIME)
		return ("Frag reassembly time exceeded");
	return (NULL);
}

static void	print_ip_fields(const struct iphdr *ip)
{
	struct in_addr	address;

	ft_printf(" %x  %x  ", ip->version, ip->ihl);
	print_hex(ip->tos, 2);
	ft_printf(" ");
	print_hex(ntohs(ip->tot_len), 4);
	ft_printf(" ");
	print_hex(ntohs(ip->id), 4);
	ft_printf("   %x ", ntohs(ip->frag_off) >> 13);
	print_hex(ntohs(ip->frag_off) & 0x1FFF, 4);
	ft_printf("  ");
	print_hex(ip->ttl, 2);
	ft_printf("  ");
	print_hex(ip->protocol, 2);
	ft_printf(" ");
	print_hex(ntohs(ip->check), 4);
	address.s_addr = ip->saddr;
	ft_printf(" %s ", inet_ntoa(address));
	address.s_addr = ip->daddr;
	ft_printf(" %s \n", inet_ntoa(address));
}

static void	print_dump(const uint8_t *data, const struct iphdr *ip,
		const struct icmphdr *icmp)
{
	size_t	index;

	ft_printf("IP Hdr Dump:\n ");
	index = 0;
	while (index < sizeof(*ip))
	{
		print_hex(data[index] << 8 | data[index + 1], 4);
		ft_printf(" ");
		index += 2;
	}
	ft_printf("\nVr HL TOS  Len   ID Flg  off TTL Pro  cks      Src\tDst\tData\n");
	print_ip_fields(ip);
	ft_printf("ICMP: type %u, code %u, size %d, id 0x", icmp->type, icmp->code,
		ntohs(ip->tot_len) - ip->ihl * 4);
	print_hex(ntohs(icmp->un.echo.id), 4);
	ft_printf(", seq 0x");
	print_hex(ntohs(icmp->un.echo.sequence), 4);
	ft_printf("\n");
}

static size_t	read_headers(const uint8_t *data, size_t size,
		struct iphdr *ip, struct icmphdr *icmp)
{
	size_t	offset;

	if (size < sizeof(*ip))
		return (0);
	ft_memcpy(ip, data, sizeof(*ip));
	offset = ip->ihl * 4;
	if (size < offset + sizeof(*icmp))
		return (0);
	ft_memcpy(icmp, data + offset, sizeof(*icmp));
	return (offset);
}

void	handle_error(const t_ping *ping, const uint8_t *buffer, size_t size)
{
	struct iphdr	ip;
	struct icmphdr	icmp;
	struct in_addr	source;
	const char		*message;
	size_t			offset;

	offset = read_headers(buffer, size, &ip, &icmp);
	if (offset == 0)
		return ;
	message = error_message(icmp.type, icmp.code);
	if (message == NULL)
		return ;
	source.s_addr = ip.saddr;
	buffer += offset + sizeof(icmp);
	if (read_headers(buffer, size - offset - sizeof(icmp), &ip, &icmp) == 0
		|| ip.protocol != IPPROTO_ICMP || icmp.type != ICMP_ECHO
		|| ntohs(icmp.un.echo.id) != ping->id)
		return ;
	ft_printf("%d bytes from %s: %s\n", (int)(size - offset),
		inet_ntoa(source), message);
	if (ping->verbose)
		print_dump(buffer, &ip, &icmp);
}
