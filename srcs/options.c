#include "ft_ping.h"

static int	parse_number(const char *text, unsigned long min, unsigned long max,
		int *value)
{
	char			*end;
	unsigned long	number;

	number = strtoul(text, &end, 0);
	if (end == text || *end != '\0')
		ft_fprintf(STDERR_FILENO, "ft_ping: invalid value (`%s' near `%s')\n",
			text, end);
	else if (number > max)
		ft_fprintf(STDERR_FILENO, "ft_ping: option value too big: %s\n", text);
	else if (number < min)
		ft_fprintf(STDERR_FILENO, "ft_ping: option value too small: %s\n",
			text);
	else
	{
		*value = number;
		return (0);
	}
	return (-1);
}

t_parse	handle_value(int option, t_ping *ping)
{
	int	status;

	if (option == OPT_TTL)
		status = parse_number(optarg, 1, 255, &ping->ttl);
	else if (option == 'T')
		status = parse_number(optarg, 0, 255, &ping->tos);
	else if (option == 'l')
		status = parse_number(optarg, 0, INT_MAX, &ping->preload);
	else
		status = parse_number(optarg, 1, INT_MAX, &ping->timeout);
	if (status == -1)
		return (PARSE_ERROR);
	return (PARSE_OK);
}
