NAME = philo

# Dossiers
SRC_DIR = src
OBJ_DIR = obj
INC_DIR = includes

# Fichiers
SRCS = 	src/main.c \
		src/init_philo_and_forks.c \
		src/parsing.c \
		src/one_philo.c \
		src/utils.c \
		src/print_action.c \
		src/check_dead_and_full.c \
		src/start_feast.c \
		src/actions.c

OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
DEPS = $(OBJS:.o=.d)

# Compilateur et flags
CC = cc
VLG = valgrind --leak-check=full \
         --show-leak-kinds=all \
         --track-origins=yes
CFLAGS = -Wall -Wextra -Werror -g3 -I$(INC_DIR)

# **************************************************************************** #
#                          Règles de compilation                               #
# **************************************************************************** #

all: $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

# **************************************************************************** #
#                               Règles auxiliaires                             #
# **************************************************************************** #

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

test: $(NAME)
	$(VLG) ./$(NAME)

.PHONY: all clean fclean re test
