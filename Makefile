NAME = codexion

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread -g

SRCS = codexion.c function_tools.c data_manager.c parsing.c tasks.c function_tools2.c dongles_manager.c min_heap.c bin_tree.c clean_up.c

OBJS = $(SRCS:.c=.o)

RM = rm -f

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: clean

