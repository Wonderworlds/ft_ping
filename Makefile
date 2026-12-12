# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: fmauguin <fmauguin@student.42.fr >         +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2020/12/12 14:25:17 by fmauguin          #+#    #+#              #
#    Updated: 2026/12/12 00:00:00 by fmauguin         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

SHELL				:=	/bin/sh

NAME				:=	ft_ping
DEBUGNAME			:=	$(NAME).debug

LIBFT				:=	libft/libft.a

SRCDIR				:=	./srcs
INCLUDEDIR			:=	./includes libft/Include

OBJDIR				:=	./obj
DEBUGDIR			:=	./debugobj

SRCS				:=	main.c parse.c usage.c resolve.c socket.c send.c recv.c \
						print.c loop.c stats.c error.c options.c

CC					:=	cc
RM					:=	rm

CCFLAGS				:=	-Wall -Wextra -Werror
LIBFLAGS			:=	-lm
OPTFLAG				:=

TARGET				:=	$(NAME)
OUTDIR				:=	$(OBJDIR)

ifdef DEBUG
	OPTFLAG			:=	-g3 -DDEBUG
	TARGET			:=	$(DEBUGNAME)
	OUTDIR			:=	$(DEBUGDIR)
endif

OBJS				:=	$(addprefix $(OUTDIR)/,$(SRCS:.c=.o))
DEPS				:=	$(OBJS:.o=.d)

all					:	$(NAME)

$(OUTDIR)/%.o		:	$(SRCDIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) -c -MMD -MP $(CCFLAGS) $(OPTFLAG) $(addprefix -I ,$(INCLUDEDIR)) $< -o $@

$(TARGET)			:	$(OBJS) $(LIBFT)
	$(CC) $(CCFLAGS) $(OPTFLAG) -o $@ $(OBJS) $(LIBFT) $(LIBFLAGS)

ifndef DEBUG
$(DEBUGNAME)		:	FORCE
	$(MAKE) $(DEBUGNAME) DEBUG=1
endif

debug				:	$(DEBUGNAME)

$(LIBFT)			:
	$(MAKE) -C $(dir $(LIBFT))

clean				:
	$(MAKE) -C $(dir $(LIBFT)) fclean
	$(RM) -rf $(OBJDIR) $(DEBUGDIR)

fclean				:	clean
	$(RM) -f $(NAME) $(DEBUGNAME)

re					:	fclean
	$(MAKE) all

# ------------------------------ Docker (tests) ------------------------------ #

COMPOSE				:=	docker compose

up					:
	$(COMPOSE) up -d --build

shell				:	up
	$(COMPOSE) exec ft_ping bash

down				:
	$(COMPOSE) down

.PHONY				:	all clean fclean re debug up shell down

-include	$(DEPS)

FORCE				: