##
## EPITECH PROJECT, 2024
## Zappy Server
## File description:
## Makefile
##

NAME	= zappy_server

CXX		= g++
CXXFLAGS = -Wall -Wextra -Werror -std=c++17 -I include

SRC		= src/main.cpp \
		src/ArgsParse.cpp \
		src/Server.cpp \
		src/Map.cpp \
		src/Protocol.cpp \
		src/Commands.cpp \
		src/Resource.cpp

OBJ		= $(SRC:.cpp=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
