##
## EPITECH PROJECT, 2025
## Zappy GUI
## File description:
## Makefile
##

NAME	= zappy_gui

CXX		= g++
SFML_CFLAGS	= $(shell pkg-config --cflags sfml-graphics sfml-window sfml-system sfml-network 2>/dev/null || echo "-I/opt/homebrew/include")
SFML_LIBS	= $(shell pkg-config --libs sfml-graphics sfml-window sfml-system sfml-network 2>/dev/null || echo "-L/opt/homebrew/lib -lsfml-graphics -lsfml-window -lsfml-system -lsfml-network")

CXXFLAGS = -Wall -Wextra -Werror -std=c++17 -I./include $(SFML_CFLAGS)
LDFLAGS	= $(SFML_LIBS)

SRC		= src/main.cpp \
		  src/Args.cpp \
		  src/Network.cpp \
		  src/Parser.cpp \
		  src/Map.cpp \
		  src/Player.cpp \
		  src/Eggs.cpp \
		  src/Team.cpp \
		  src/Timer.cpp \
		  src/Frequency.cpp \
		  src/Camera.cpp \
		  src/Console.cpp \
		  src/ConsoleCommandHandler.cpp \
		  src/CommandValidator.cpp \
		  src/MessagesView.cpp \
		  src/IncantationView.cpp \
		  src/ExpulsionView.cpp \
		  src/SidePanel.cpp \
		  src/InventoryView.cpp \
		  src/Item.cpp \
		  src/Legend.cpp \
		  src/Death.cpp \
		  src/TileInfo.cpp \
		  src/MapInfo.cpp

OBJ		= $(SRC:.cpp=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
