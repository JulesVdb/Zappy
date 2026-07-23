/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** ConsoleCommandHandler.cpp
*/

#include "ConsoleCommandHandler.hpp"
#include <iostream>
#include <sstream>

bool ConsoleCommandHandler::handle(const std::string &cmd,
    CommandValidator &validator, GameState &state, Network &net) const
{
    if (!validator.isValid(cmd)) {
        std::cerr << "[GUI] invalid command: " << cmd << "\n";
        return false;
    }
    if (!queuePrintRequest(cmd, state))
        return false;
    net.send(cmd);
    return true;
}

bool ConsoleCommandHandler::queuePrintRequest(const std::string &cmd,
    GameState &state)
{
    std::istringstream cs(cmd);
    std::string type;
    std::string id;

    cs >> type >> id;
    if (type == "ppo" || type == "plv" || type == "pin") {
        int pid = -1;

        try {
            pid = std::stoi(id.substr(1));
        } catch (const std::exception &) {
            pid = -1;
        }
        if (!state.players().count(pid)) {
            std::cerr << "[GUI] player " << id << " doesn't exist\n";
            return false;
        }
        state.awaitingPrints().insert(type + id);
    } else if (type == "sgt") {
        state.awaitingPrints().insert("sgt");
    }
    return true;
}
