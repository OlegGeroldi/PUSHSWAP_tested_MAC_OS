NAME		= push_swap

CC			= gcc
CFLAGS		= -Wall -Wextra -Werror

# Список всех файлов, которые мы написали
SRC			= main.c \
			  stack_utils.c \
			  split_utils.c \
			  validation.c \
			  operations_1.c \
			  operations_2.c \
			  operations_3.c \
			  sort_small.c \
			  sort_big.c \
			  index.c

OBJ			= $(SRC:.c=.o)

HEADER		= push_swap.h

# Правило по умолчанию
all: $(NAME)

# Компиляция программы
$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

# Компиляция объектных файлов (зависит от хедера)
%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re