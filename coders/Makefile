CC = cc
NAME = codexion.a
CFLAGS = -Wall -Wextra -Werror
SRC = parsing_arg.c fill_program.c dongles.c coders.c monitoring.c utils.c
OBJ = $(SRC:.c=.o)

all: $(NAME)
$(NAME): $(OBJ)
	ar rcs $(NAME) $(OBJ)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re:	fclean all