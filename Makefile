# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: oabu-awa <oabu-awa@student.42amman.com>    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/01 07:41:16 by oabu-awa          #+#    #+#              #
#    Updated: 2026/12/01 07:41:18 by oabu-awa         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = push_swap

CC = cc
CFLAGS = -Wall -Wextra -Werror -Iinclude

SRCS = main.c \
	   bench.c \
	   cleanup.c \
	   push.c \
	   swap.c \
	   rotate.c \
	   rev_rotate.c \
	   assign_index.c \
	   simple.c \
	   medium.c \
	   complex.c \
	   sortthree.c \
	   pushbacka.c \
	   adaptive.c \
	   checkandparse.c \
	   parse.c \
	   disorder.c \
	   utils.c \
	   split.c

OBJ_DIR = obj
OBJS = $(addprefix $(OBJ_DIR)/,$(SRCS:.c=.o))

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)/%.o: %.c push_swap.h
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
