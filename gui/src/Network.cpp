/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Network.cpp
*/

#include <iostream>
#include "Network.hpp"

bool Network::connect(const Args &args)
{
    auto ip = sf::IpAddress::resolve(args.host());

    if (!ip || _socket.connect(*ip, args.port()) != sf::Socket::Status::Done) {
        std::cerr << "Erreur: impossible de se connecter a "
                  << args.host() << ":" << args.port() << "\n";
        return false;
    }
    std::cout << "Connecte au serveur " << args.host() << ":" << args.port() << "\n";
    return true;
}

bool Network::handshake()
{
    char buf[4096];
    std::size_t received = 0;

    if (_socket.receive(buf, sizeof(buf) - 1, received) != sf::Socket::Status::Done
        || received == 0) {
        std::cerr << "Erreur: handshake impossible avec le serveur\n";
        return false;
    }
    buf[received] = '\0';
    if (std::string(buf) != "WELCOME\n") {
        std::cerr << "Erreur: message initial inattendu du serveur: " << buf;
        return false;
    }
    std::cout << "Serveur: " << buf;

    std::string msg = "GRAPHIC\n";
    if (_socket.send(msg.c_str(), msg.size()) != sf::Socket::Status::Done) {
        std::cerr << "Erreur: impossible d'envoyer GRAPHIC au serveur\n";
        return false;
    }
    _socket.setBlocking(false);
    return true;
}

void Network::send(const std::string &cmd)
{
    const std::string msg = cmd + "\n";
    std::size_t total = 0;

    while (total < msg.size()) {
        std::size_t sent = 0;
        sf::Socket::Status status =
            _socket.send(msg.data() + total, msg.size() - total, sent);
        total += sent;
        if (status != sf::Socket::Status::Done &&
            status != sf::Socket::Status::Partial)
            break;
    }
}

void Network::poll(Parser &parser, GameState &state)
{
    char data[4096];
    std::size_t recv = 0;
    sf::Socket::Status status;

    do {
        recv = 0;
        status = _socket.receive(data, sizeof(data), recv);
        if (status == sf::Socket::Status::Done && recv > 0)
            parser.feed(std::string(data, recv), state);
    } while (status == sf::Socket::Status::Done);
}
