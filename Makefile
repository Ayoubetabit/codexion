NAME	= codexion

CC		= cc
CFLAGS	= -Wall -Wextra -Werror -pthread
SRCS	= 	src/main.c \
			src/codexion.c \
			src/function_tools.c \
			src/data_manager.c \
			src/parsing.c \
			src/tasks.c \
			src/function_tools2.c \
			src/dongles_manager.c \
			src/min_heap1.c \
			src/min_heap2.c \
			src/min_heap3.c \
			src/clean_up.c \
			src/create_elements.c \
			src/dongles_manager_helper.c 

OBJS = $(SRCS:.c=.o)

HEADER = src/codexion.h
RM = rm -f

all: $(NAME)

$(NAME): $(OBJS)
	$(CC)  $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c $(HEADER)
	$(CC)  $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: clean

