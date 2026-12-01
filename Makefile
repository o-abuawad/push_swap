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

SRCS = src/main.c \
	   src/bench.c \
	   src/cleanup.c \
	   src/ops/push.c \
	   src/ops/swap.c \
	   src/ops/rotate.c \
	   src/ops/rev_rotate.c \
	   src/algo/assign_index.c \
	   src/algo/simple.c \
	   src/algo/medium.c \
	   src/algo/complex.c \
	   src/algo/sortthree.c \
	   src/algo/pushbacka.c \
	   src/algo/adaptive.c \
	   src/parsing/checkandparse.c \
	   src/parsing/parse.c \
	   src/parsing/disorder.c \
	   src/parsing/utils.c \
	   src/parsing/split.c

OBJ_DIR = obj
OBJS = $(addprefix $(OBJ_DIR)/,$(SRCS:.c=.o))

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)/%.o: %.c include/push_swap.h
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
