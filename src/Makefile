##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## .
##

SRC =	main.c \
	program_auth.c \
	program_exec.c \
	program_passwd.c \
	program_policy.c \

OBJ = $(SRC:.c=.o)

NAME = my_sudo

all:	$(NAME)

$(NAME):
	clang -o $(NAME) $(SRC) -I../include/ -L../lib/my -lmy -lcrypt
	mv -f $(NAME) ../

debug:
	epiclang -o $(NAME) $(SRC) -I../include/ -L../lib/my -lmy -lcrypt -g3
	mv $(NAME) ../

fclean:
	find -name '*~' -delete -o -name '#*#' -delete
	cd ../ && rm -f $(NAME)

clean:
	find -name '*~' -delete -o -name '#*#' -delete

re: fclean all
