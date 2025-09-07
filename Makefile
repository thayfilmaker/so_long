# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: sousa <sousa@student.42.fr>                +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/30 05:55:33 by sousa             #+#    #+#              #
#    Updated: 2025/09/07 06:45:19 by sousa            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME	= so_long

SRC		= src/main.c \
		  src/graphics.c \
		  src/player.c \
		  src/player_utils.c \
		  src/map.c \
		  src/validate_map.c \
		  src/validate_utils.c \
		  src/utils.c \
		  src/path.c \
		  src/path_utils.c

OBJ		= $(SRC:.c=.o)

CC		= gcc
CFLAGS	= -Wall -Wextra -Werror -I./include -I/Users/sousa/Desktop/minilibx

MLX_FLAGS = -L/Users/sousa/Desktop/minilibx -lmlx -framework OpenGL -framework AppKit

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) -o $(NAME) $(MLX_FLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

norm:
	norminette $(SRC) include/so_long.h
