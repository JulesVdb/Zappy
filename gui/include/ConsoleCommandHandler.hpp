/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** ConsoleCommandHandler.hpp
*/

#pragma once

#include <string>
#include "CommandValidator.hpp"
#include "GameState.hpp"
#include "Network.hpp"

class ConsoleCommandHandler {
public:
    bool handle(const std::string &cmd, CommandValidator &validator,
        GameState &state, Network &net) const;

private:
    static bool queuePrintRequest(const std::string &cmd, GameState &state);
};
