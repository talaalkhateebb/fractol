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
LIBFT_DIR = libft
mini_lx = minilibx-linux
LIBFT = $(LIBFT_DIR)/libft.a
SRC = src/main.c \
	  src/draw.c \
	  src/zoom.c \
	  src/output.c \
	  src/handel.c

OBJ = $(SRC:.c=.o)

MLX = $(mini_lx)/libmlx.a

CC = cc
CFLAGS = -Wall -Wextra -Werror -Iminilibx-linux -I$(LIBFT_DIR)
LDFLAGS = -Lminilibx-linux -lmlx -lXext -lX11 -lm -L$(LIBFT_DIR) -lft

all: $(LIBFT) $(NAME) $(MLX)

$(MLX):
	make -C $(mini_lx)
$(LIBFT):
	make -C $(LIBFT_DIR)

$(NAME): $(OBJ) $(LIBFT) $(MLX)
	$(CC) $(CFLAGS) $(OBJ) $(MLX) $(LIBFT) $(LDFLAGS) -o $(NAME)

clean:
	rm -f $(OBJ)
	make -C $(LIBFT_DIR) clean
	make -C $(mini_lx) clean

fclean: clean
	rm -f $(NAME)
	make -C $(LIBFT_DIR) fclean
	make -C $(mini_lx) clean

re: fclean all

.PHONY: all clean fclean re
