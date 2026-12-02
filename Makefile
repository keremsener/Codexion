# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ksener <ksener@student.42kocaeli.com.tr    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/02 12:15:00 by ksener            #+#    #+#              #
#    Updated: 2026/12/02 12:15:00 by ksener           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# =========================================
# ANSI Escape Sequences
# =========================================

# Basic
ESC				:=	\033
RESET			:=	$(ESC)[0m

# Colors
GREEN			:=	$(ESC)[0;32m
YELLOW			:=	$(ESC)[0;33m
RED				:=	$(ESC)[0;31m
BLUE			:=	$(ESC)[0;34m

# Text Styles
BOLD			:=	$(ESC)[1m
DIM				:=	$(ESC)[2m
INVERSE			:=	$(ESC)[7m

# =========================================
# Compilation
# =========================================

NAME			=	codexion

LIBFT_DIR		=	libft
LIBFT			=	$(LIBFT_DIR)/libft.a

CC				=	cc
CFLAGS			=	-Wall -Wextra -Werror -pthread
INCLUDES		=	-I . -I $(LIBFT_DIR)

SRCS			=	main.c \
					init.c \
					parse.c \
					routine.c \
					monitor.c \
					heap.c \
					utils.c \
					dongles/dongle.c \
					dongles/utils.c

OBJS			=	$(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(LIBFT) $(OBJS)
	@printf "$(GREEN)$(BOLD)[$(NAME)]$(RESET)"
	@printf "$(GREEN) Linking$(RESET)\n"
	@$(CC) $(CFLAGS) $(INCLUDES) $(OBJS) $(LIBFT) -o $@

$(LIBFT):
	@printf "$(BLUE)$(BOLD)[$(LIBFT_DIR)]$(RESET)"
	@printf "$(BLUE) Creating library$(RESET)\n"
	@$(MAKE) -s -C $(LIBFT_DIR)

%.o: %.c codexion.h
	@printf "$(DIM)$(BOLD)[$(NAME)]$(RESET)"
	@printf "$(DIM) Compiling $<$(RESET)\n"
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	@printf "$(YELLOW)Cleaning objects$(RESET)\n"
	@rm -f $(OBJS)
	@$(MAKE) -s -C $(LIBFT_DIR) clean

fclean: clean
	@printf "$(RED)Cleaning all$(RESET)\n"
	@rm -f $(NAME)
	@$(MAKE) -s -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re