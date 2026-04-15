CC = cc
NAME = codexion
CFLAGS = -Wall -Wextra -Werror -pthread
SRC =	utils/utils.c utils/parsing_arg.c utils/chooser.c \
		init/init_dongles.c init/init_coders.c init/init_program.c init/init_thread.c \
		scheduler/fifo.c scheduler/edf.c \
		monitoring.c \
		main.c
OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -pthread -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re:	fclean all