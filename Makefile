NAME = fdf
B_NAME = fdf_bonus

CC=cc
CFLAGS= -Wall -Wextra -I incs -I libft -g #TODO  -Werror

LIBFT_DIR = libft/
SRC_DIR = src/
BNS_DIR = bonus/
OBJ_DIR = obj/
B_OBJ_DIR = b_obj/
LIBFT = $(LIBFT_DIR)libft.a

SRC = fdf.c

B_SRC = 

OBJ = $(SRC:.c=.o)
B_OBJ = $(B_SRC:.c=.o)

OBJS = $(addprefix $(OBJ_DIR), $(OBJ))
B_OBJS = $(addprefix $(B_OBJ_DIR), $(B_OBJ))

all: $(NAME)

bonus: $(B_NAME)

$(B_NAME): $(B_OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(B_OBJS) $(LIBFT) -o $(B_NAME)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

$(OBJ_DIR)%.o : $(SRC_DIR)%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) $< -c  -o $@

$(B_OBJ_DIR)%.o : $(BNS_DIR)%.c | $(B_OBJ_DIR)
	$(CC) $(CFLAGS) $< -c -o $@

$(OBJ_DIR):
	mkdir -p obj

$(B_OBJ_DIR):
	mkdir -p b_obj

$(LIBFT):
	make -sC libft


fclean: clean
	make fclean -sC $(LIBFT_DIR)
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
