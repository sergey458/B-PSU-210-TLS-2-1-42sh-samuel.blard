##
## EPITECH PROJECT, 2021
## Minishell2
## File description:
## Makefile
##

## Variable to be modified
rm = rm -rf

TARGET = 42sh

CFLAGS = -Iinclude

LDFLAGS = -L./ -lmy

SRC = 	sources/mysh.c	\
		sources/init.c	\
		sources/pipe.c	\
		sources/my_manage_builtin.c	\
		sources/cd_builtin.c	\
		sources/env_builtin.c	\
		sources/arg_separator.c	\
		sources/arg_separator_rest.c	\
		sources/conditionnal.c 	\
		sources/pipe.c	\

OBJ = $(SRC:.c=.o)

LIB_MAKE_PATH = lib/my/

LIB = libmy.a

all: $(LIB) $(TARGET)

%.o: %.c
	@$(CC) $(CFLAGS) -c -o $@ $^\
	&& printf "[\033[1;35mcompiled\033[0m] % 29s\n" $< | tr ' ' '.'\
	|| printf "[\033[1;31merror\033[0m] % 29s\n" $< | tr ' ' '.'

$(LIB):
	@$(MAKE) -C $(LIB_MAKE_PATH)

$(TARGET): $(OBJ)
	@$(CC) -o $@ $^ $(LDFLAGS)
	@echo -e "\e[1;36mFinished compiling $@\e[0m"

.PHONY: all fclean clean re

debug: CFLAGS += -g3
debug: clean all

clean:
	@$(rm) $(OBJ)
	@echo "Removed .o files"
	@$(MAKE) -C $(LIB_MAKE_PATH) clean

fclean: clean
	@$(rm) $(TARGET)
	@echo "Removed binary file"
	@$(MAKE) -C $(LIB_MAKE_PATH) fclean

re: fclean all
