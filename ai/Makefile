##
## EPITECH PROJECT, 2024
## Zappy AI
## File description:
## Makefile
##

NAME	= zappy_ai

SRC_DIR	= src

all: $(NAME)

$(NAME):
	@printf '#!/usr/bin/env python3\nimport sys, os\nsys.path.insert(0, os.path.join(os.path.dirname(__file__), "$(SRC_DIR)"))\nfrom main import main\nmain()\n' > $(NAME)
	@chmod +x $(NAME)

clean:

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
