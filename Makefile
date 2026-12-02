# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ksener <ksener@student.42kocaeli.com.tr    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/02 12:15:00 by ksener            #+#    #+#              #
#    Updated: 2026/12/02 12:57:00 by ksener           ###   ########.fr        #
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

SRC_DIR			=	src
BUILD_DIR		=	$(SRC_DIR)/build
NAME			=	codexion

CC				=	cc
CFLAGS			=	-Wall -Wextra -Werror -pthread
INCLUDES		=	-I $(SRC_DIR)

SRCS			=	$(SRC_DIR)/main.c \
					$(SRC_DIR)/init.c \
					$(SRC_DIR)/parse.c \
					$(SRC_DIR)/routine.c \
					$(SRC_DIR)/monitor.c \
					$(SRC_DIR)/heap.c \
					$(SRC_DIR)/utils.c \
					$(SRC_DIR)/dongles/dongle.c \
					$(SRC_DIR)/dongles/utils.c

OBJS			=	$(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))

all: $(NAME)

$(NAME): $(OBJS)
	@printf "$(GREEN)$(BOLD)[$(NAME)]$(RESET)"
	@printf "$(GREEN) Linking$(RESET)\n"
	@$(CC) $(CFLAGS) $(INCLUDES) $(OBJS) -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c $(SRC_DIR)/codexion.h
	@printf "$(DIM)$(BOLD)[$(NAME)]$(RESET)"
	@printf "$(DIM) Compiling $<$(RESET)\n"
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	@printf "$(YELLOW)Cleaning objects$(RESET)\n"
	@rm -f $(OBJS)

fclean: clean
	@printf "$(RED)Cleaning all$(RESET)\n"
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re