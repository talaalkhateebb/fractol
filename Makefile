# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: talkhati <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/01/01 14:25:04 by talkhati          #+#    #+#              #
#    Updated: 2026/01/01 14:25:10 by talkhati         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = fractol
SRC = src/main.c \
	  src/draw.c \
	  src/events.c \
	  src/fractals.c \
	  src/utils.c
OBJ = $(SRC:.c=.o)

MLX = minilibx-linux/libmlx.a

CC = cc
CFLAGS = -Wall -Wextra -Werror -Iminilibx-linux
LDFLAGS = -Lminilibx-linux -lmlx -lXext -lX11 -lm

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(MLX) $(LDFLAGS) -o $(NAME)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all 

.PHONY: all clean fclean re
