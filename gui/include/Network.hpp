/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Network.hpp
*/

#pragma once

#include <SFML/Network.hpp>
#include "Args.hpp"
#include "GameState.hpp"
#include "Parser.hpp"

class Network {
public:
    bool connect(const Args &args);
    bool handshake();
    void poll(Parser &parser, GameState &state);
    void send(const std::string &cmd);

private:
    sf::TcpSocket _socket;
};
