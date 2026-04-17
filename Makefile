CC = cc
NAME = codexion
CFLAGS = -Wall -Wextra -Werror -pthread
SRC =	coders/utils/utils.c coders/utils/parsing_arg.c coders/utils/chooser.c coders/utils/routine.c coders/utils/cooldown.c\
		coders/init/init_dongles.c coders/init/init_coders.c coders/init/init_program.c coders/init/init_thread.c \
		coders/scheduler/fifo.c coders/scheduler/edf.c \
		coders/monitoring.c \
		coders/main.c
OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re:	fclean all