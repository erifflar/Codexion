CC = cc
NAME = codexion
CFLAGS = -Wall -Wextra -Werror -pthread
SRC =	coders/utils/coders/utils.c coders/utils/parsing_arg.c coders/utils/chooser.c \
		coders/init/init_dongles.c coders/init/init_coders.c coders/init/init_program.c coders/init/init_thread.c \
		coder/scheduler/fifo.c coder/scheduler/edf.c \
		coder/monitoring.c \
		coder/main.c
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