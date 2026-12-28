NAME = fractol

SRC = main.c utils.c mandelbrot.c julia.c

OBJ = $(SRC:.c=.o)

MLX_DIR =  ./minilibx-linux


MLX_FLAGS = -I $(MLX_DIR) -L $(MLX_DIR) -lmlx -lXext -lX11 -lm


CC = gcc
CFLAGS = -Wall -Wextra -Werror


all: $(NAME)


$(NAME): $(OBJ)
	$(CC) $(OBJ) $(MLX_FLAGS) -o $(NAME)


%.o: %.c
	$(CC) $(CFLAGS) -I$(MLX_DIR) -c $< -o $@


clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

