#ifndef FT_LOG_H
# define FT_LOG_H

# include "libft.h"

# ifdef DEBUG
#  define LOG_DEBUG(...) \
	do \
	{ \
		ft_fprintf(STDERR_FILENO, "[DEBUG] %s:%d %s(): ", __FILE__, __LINE__, __func__); \
		ft_fprintf(STDERR_FILENO, __VA_ARGS__); \
		ft_fprintf(STDERR_FILENO, "\n"); \
	} while (0)
# else
#  define LOG_DEBUG(...) ((void)0)
# endif

#endif
