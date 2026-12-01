##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## .
##

SRC = $(wildcard *.c)

OBJ = $(SRC:.c=.o)

NAME = libmy.a

all:	$(NAME)

$(NAME):	$(OBJ)
	ar rc $(NAME) $(OBJ)
	cp $(wildcard *.h) ../../include

clean:
	rm -f $(OBJ)
	rm -f *.o

fclean:	clean
	rm -f $(NAME)
	find -name '*~' -delete -o -name '#*#' -delete
	cd .. && rm -f $(NAME)

re:	fclean all
