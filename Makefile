# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: bpetrovi <bpetrovi@student.42heilbronn.    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/05/14 23:31:35 by bpetrovi          #+#    #+#              #
#    Updated: 2025/08/11 02:48:38 by bpetrovi         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = game
CFLAGS = -Wall -Wextra -Werror -g
SRC = so_long.c so_long_utils.c so_long_utils_extra.c so_long_init.c so_long_map.c so_long_map_verify.c so_long_textures.c so_long_movement.c 
OBJ = ${SRC:.c=.o}
HEADERS	= -I ./include -I $(LIBMLX)/include
LIBMLX = MLX42
LIBS = $(LIBMLX)/build/libmlx42.a -ldl -lglfw -pthread -lm
LIBFT_DIR = libft
LIBFT = ${LIBFT_DIR}/libft.a

all: libmlx ${NAME}

libmlx:
	@cmake $(LIBMLX) -DDEBUG=1 -B $(LIBMLX)/build && make -C $(LIBMLX)/build -j4

${NAME}: ${OBJ} ${LIBFT}
	@$(CC) $(OBJ) ${LIBFT} $(LIBS) $(HEADERS) -o $(NAME)

%.o: %.c
	cc ${CFLAGS} -c $< -o $@ -g

${LIBFT}:
	make -C ${LIBFT_DIR}

fclean: clean
	make fclean -C ${LIBFT_DIR}
	rm -f ${NAME}

clean:
	rm -f ${OBJ}
	make clean -C ${LIBFT_DIR}
	@rm -rf $(LIBMLX)/build

re: fclean all

.PHONY: all clean fclean re libmlx