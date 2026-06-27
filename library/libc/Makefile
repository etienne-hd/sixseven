CC = cc
CFLAGS = -Wall -Wextra -Werror -Iinclude -m32 -fno-builtin -fno-stack-protector -nostdlib -nodefaultlibs
NAME = libc.a

OBJ_DIR = .build/
SRC_DIR = source/
INC_DIR = include/

INCLUDE = $(INC_DIR)libc.h
SOURCE = $(SRC_DIR)strlen.c \
	$(SRC_DIR)itoa.c \
	$(SRC_DIR)itoh.c \
	$(SRC_DIR)strcmp.c \
	$(SRC_DIR)memcpy.c \
	$(SRC_DIR)memset.c

OBJS = $(SOURCE:$(SRC_DIR)%.c=$(OBJ_DIR)%.o)

all: $(NAME)

$(NAME): $(OBJS)
	ar rcs $(NAME) $(OBJS)

$(OBJ_DIR)%.o: $(SRC_DIR)%.c $(INCLUDE)
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
