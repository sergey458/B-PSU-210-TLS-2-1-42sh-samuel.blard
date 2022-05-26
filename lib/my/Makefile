##
## EPITECH PROJECT, 2021
## Task 01
## File description:
## Compiles library, cleans folder and puts my.h in ../../include/
##

SRC =   my_concat.c					\
		my_find_first_occurence.c	\
		my_manage_array.c			\
		my_put_nbr.c				\
		my_putchar.c				\
		my_putstr.c 				\
		my_strcmp.c					\
		my_strcopy.c				\
		my_strlen.c					\
		my_str_clean.c				\

HDR = libmy.h \

HDR_FILES = libmy.h \

OBJ = $(SRC:.c=.o)

NAME = compile_lib

%.o: %.c
	@$(CC) $(CFLAGS) -c -o $@ $^\
	&& printf "[\033[1;35mcompiled\033[0m]% 50s\n" $< | tr ' ' '.'\
	|| printf "[\033[1;31merror\033[0m]% 50s\n" $< | tr ' ' '.'

.PHONY: all clean fclean re

all: $(NAME)

$(NAME): $(OBJ)
	@cp $(HDR) ../../include
	@ar rc libmy.a $(OBJ)
	@cp libmy.a ../..
	@printf "\e[1;36mFinished compiling library\e[0m\n"

clean:
	@rm -f ../../libmy.a
	@echo "Removed root's libmy.a"

fclean: clean
	@rm -f $(OBJ)
	@rm -f ./libmy.a
	@rm -f ../libmy.a
	@cd ../../include/ && rm -f $(HDR_FILES)
	@printf "\e[1;32mDeleted all .o in lib and all libmy.a\e[0m\n"

re: fclean all
