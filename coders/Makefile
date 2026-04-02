CC = cc
NAME = codexion.a
CFLAGS = -Wall -Wextra -Werror
SRC =	utils/utils.c utils/parsing_arg.c utils/chooser.c \
		init/init_dongles.c init/init_coders.c init/init_program.c init/init_thread.c \
		scheduler/fifo.c scheduler/edf.c \
		monitoring.c
OBJ = $(SRC:.c=.o)

all: $(NAME) $(EXEC)
$(NAME): $(OBJ)
	ar rcs $(NAME) $(OBJ)

$(EXEC): main.c $(NAME)
	$(CC) $(CFLAGS) main.c $(NAME) -o -g $(EXEC)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re:	fclean all