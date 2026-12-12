#include "libft.h"

int	ft_fprintf(int fd, const char *format, ...)
{
	va_list	args;
	int		len;

	va_start(args, format);
	len = ft_vfprintf(fd, format, &args);
	va_end(args);
	return (len);
}
