NAME = codexion

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread -g
DBGT = -fsanitize=thread -g3
SRCS = main.c codexion.c function_tools.c data_manager.c\
		parsing.c tasks.c function_tools2.c dongles_manager.c\
		min_heap1.c min_heap2.c min_heap3.c clean_up.c\
		create_elements.c dongles_manager_helper.c 

OBJS = $(SRCS:.c=.o)

RM = rm -f

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(DBGT) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c
	$(CC) $(DBGT) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: clean

