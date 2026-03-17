NAME = philo


CFLAGS = -Wall -Wextra -Werror -Iincludes -g
CC = cc

SRCS = main.c \
		errors/check_arguments.c \
		includes/utils.c \
		actions/actions.c \
		actions/routine.c \
		actions/supervisor.c \
		actions/free_all.c \
		actions/forks_manage.c \
		actions/threads.c \

OBJS = $(SRCS:.c=.o)


all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
