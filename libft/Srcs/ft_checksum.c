#include "libft.h"

uint16_t	ft_checksum(const void *data, size_t length)
{
	const uint8_t	*bytes;
	uint32_t		sum;
	uint16_t		word;

	bytes = data;
	sum = 0;
	while (length > 1)
	{
		ft_memcpy(&word, bytes, sizeof(word));
		sum += word;
		bytes += sizeof(word);
		length -= sizeof(word);
	}
	if (length == 1)
	{
		word = 0;
		ft_memcpy(&word, bytes, 1);
		sum += word;
	}
	while (sum >> 16)
		sum = (sum & 0xFFFF) + (sum >> 16);
	return ((uint16_t)~sum);
}
