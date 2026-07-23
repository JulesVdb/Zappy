##
## EPITECH PROJECT, 2024
## Zappy
## File description:
## Root Makefile
##

all:
	$(MAKE) -C server
	$(MAKE) -C gui
	$(MAKE) -C ai

clean:
	$(MAKE) -C server clean
	$(MAKE) -C gui clean
	$(MAKE) -C ai clean

fclean:
	$(MAKE) -C server fclean
	$(MAKE) -C gui fclean
	$(MAKE) -C ai fclean

re: fclean all

.PHONY: all clean fclean re
