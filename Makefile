##
## EPITECH PROJECT, 2025
## Core Makefile
## File description:
## Makefile at the repository of the project
##

all:
	cd lib/my/ && make $@
	cd src && make $@

debug:
	cd lib/my && make
	cd src && make debug

fclean:
	cd lib/my/ && make fclean
	cd src && make fclean
	find -name '*~' -delete -o -name '#*#' -delete

clean:
	cd lib/my/ && make clean
	cd src && make clean
	find -name '*~' -delete -o -name '#*#' -delete

re: fclean all

git:
	git add .
	git commit -m "$m"
	git push
	git status

setup:
	@sudo chown root:root my_sudo && sudo chmod u+s my_sudo
