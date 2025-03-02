NAME = fdf
B_NAME = fdf_bonus

CC=cc
CFLAGS= -Wall -Wextra -I incs -I libft -I mlx -lm -g #TODO  -Werror remove ofast
LDFLAGS = $(shell pkg-config --libs x11 xext)

LIBFT_DIR = libft/
MLX_DIR = mlx/
SRC_DIR = src/
BNS_DIR = bonus/
OBJ_DIR = obj/
B_OBJ_DIR = b_obj/
LIBFT = $(LIBFT_DIR)libft.a
MLX = $(MLX_DIR)libmlx.a

SRC = fdf.c \
	  error.c \
	  mlx_func.c \
	  map_parsing.c \
	  coord_calc.c \
	  free.c \
	  calc_utils.c \
	  conversion.c\
	  print_map.c \

B_SRC = 

OBJ = $(SRC:.c=.o)
B_OBJ = $(B_SRC:.c=.o)

OBJS = $(addprefix $(OBJ_DIR), $(OBJ))
B_OBJS = $(addprefix $(B_OBJ_DIR), $(B_OBJ))

ARGS = maps/42.fdf

all: $(NAME)

bonus: $(B_NAME)

$(B_NAME): $(B_OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(B_OBJS) $(LIBFT) -o $(B_NAME)

$(NAME): $(OBJS) $(LIBFT) $(MLX)
	$(CC) $(CFLAGS) $(LDFLAGS) $(OBJS) $(MLX) $(LIBFT) -o $(NAME)

$(OBJ_DIR)%.o : $(SRC_DIR)%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) $< -c  -o $@

$(B_OBJ_DIR)%.o : $(BNS_DIR)%.c | $(B_OBJ_DIR)
	$(CC) $(CFLAGS) $< -c -o $@

$(OBJ_DIR):
	mkdir -p obj

$(B_OBJ_DIR):
	mkdir -p b_obj

$(MLX):
	make -sC mlx -j

$(LIBFT):
	make -sC libft -j


fclean: clean
	make fclean -sC $(LIBFT_DIR)
	make clean -sC $(MLX_DIR)
	rm -f $(B_NAME) $(NAME)
	rm -rf $(OBJ_DIR) $(B_OBJ_DIR)

clean:
	make fclean -sC $(LIBFT_DIR)
	rm -rf $(OBJ_DIR) $(B_OBJ_DIR)

run: all
	./$(NAME) $(ARGS)

run2: all
	valgrind --show-leak-kinds=all --leak-check=full ./$(NAME) $(ARGS)

re: fclean all

bre: fclean bonus

.PHONY: all bonus fclean clean run run2 re bre
