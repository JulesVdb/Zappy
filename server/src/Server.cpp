/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Server.cpp
*/

#include <iostream>
#include <stdexcept>
#include <algorithm>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <poll.h>
#include "Server.hpp"

Server::Server(const Config &config)
    : _config(config), _map(config.width(), config.height()),
      _protocol(_clients, _players, _config, _map),
      _commands(_players, _map, _clients, _eggs, _nextEggId, _protocol)
{
}

Server::~Server()
{
    for (auto &client : _clients)
        close(client.fd());
    if (_serverFd != -1)
        close(_serverFd);
}

Player *Server::_playerByFd(int fd)
{
    for (auto &player : _players)
        if (player.fd() == fd)
            return &player;
    return nullptr;
}

void Server::_initSocket()
{
    _serverFd = socket(AF_INET, SOCK_STREAM, 0);
    if (_serverFd < 0)
        throw std::runtime_error("socket() failed");

    int opt = 1;
    setsockopt(_serverFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    setsockopt(_serverFd, SOL_SOCKET, SO_REUSEPORT, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(_config.port());

    if (bind(_serverFd, (sockaddr *)&addr, sizeof(addr)) < 0)
        throw std::runtime_error("bind() failed");
    if (listen(_serverFd, 10) < 0)
        throw std::runtime_error("listen() failed");
}

void Server::_acceptClient()
{
    sockaddr_in clientAddr{};
    socklen_t len = sizeof(clientAddr);

    int clientFd = accept(_serverFd, (sockaddr *)&clientAddr, &len);
    if (clientFd < 0)
        return;
    _clients.push_back(Client(clientFd));
    _protocol.sendWelcome(clientFd);
    std::cout << "  \033[32m\033[1m[+]\033[0m   " << inet_ntoa(clientAddr.sin_addr)
              << "   fd=" << clientFd << "\n";
}

void Server::_removeClient(int fd)
{
    for (auto &player : _players)
        if (player.fd() == fd)
            _protocol.broadcastPdi(player.id());
    close(fd);
    _players.erase(std::remove_if(_players.begin(), _players.end(),
        [fd](const Player &p) { return p.fd() == fd; }), _players.end());
    _clients.erase(std::remove_if(_clients.begin(), _clients.end(),
        [fd](const Client &c) { return c.fd() == fd; }), _clients.end());
    std::cout << "  \033[31m\033[1m[-]\033[0m   disconnected   fd=" << fd << "\n";
}

void Server::_spawnInitialEggs()
{
    for (const auto &team : _config.teamNames()) {
        for (unsigned int i = 0; i < _config.clientsNb(); i++) {
            Egg egg;
            egg.setId(++_nextEggId);
            egg.setPlayerId(-1);
            egg.setPos(rand() % _config.width(), rand() % _config.height());
            egg.setTeamName(team);
            egg.setTicksLeft(0);
            egg.setHatched(true);
            _eggs.push_back(egg);
        }
    }
}

int Server::_availableSlots(const std::string &team) const
{
    int count = 0;

    for (const auto &egg : _eggs)
        if (egg.hatched() && egg.teamName() == team)
            count++;
    return count;
}

bool Server::_playerSpawn(Client &client, const std::string &line)
{
    int slots = _availableSlots(line);

    _protocol.sendAiHandshake(client.fd(), slots);
    if (slots <= 0)
        return false;

    auto it = std::find_if(_eggs.begin(), _eggs.end(),
        [&line](const Egg &e) { return e.hatched() && e.teamName() == line; });
    Player player;
    player.setId(++_nextId);
    player.setFd(client.fd());
    player.setOrientation(static_cast<Orientation>(rand() % 4 + 1));
    player.setTeamName(line);
    player.setPos(it->x(), it->y());
    int eggId = it->id();
    _eggs.erase(it);
    _protocol.guiBroadcast("ebo #" + std::to_string(eggId) + "\n");

    _players.push_back(player);
    std::cout << "  \033[33m\033[1m[#" << player.id() << "]\033[0m spawned"
              << "   team=" << player.teamName() << "   pos=(" << player.x()
              << "," << player.y() << ")\n";
    _protocol.broadcastPnw(player);
    for (auto &c : _clients)
        if (c.isGui())
            _protocol.sendPin(c.fd(), player);
    return true;
}

void Server::_registerGui(Client &client)
{
    for (const auto &player : _players) {
        _protocol.sendPnw(client.fd(), player);
        _protocol.sendPin(client.fd(), player);
    }
    for (const auto &egg : _eggs) {
        int pid = (egg.playerId() > 0) ? egg.playerId() : 0;
        Protocol::sendRaw(client.fd(), "enw #" + std::to_string(egg.id()) + " #"
            + std::to_string(pid) + " " + std::to_string(egg.x()) + " "
            + std::to_string(egg.y()) + "\n");
        if (egg.hatched())
            Protocol::sendRaw(client.fd(), "eht #" + std::to_string(egg.id()) + "\n");
    }
}

void Server::_handleData(Client &client)
{
    char buf[4096];
    int n = recv(client.fd(), buf, sizeof(buf) - 1, 0);
    if (n <= 0) {
        _removeClient(client.fd());
        return;
    }
    buf[n] = '\0';
    client.buf() += buf;
    if (client.buf().size() > 4096) {
        _removeClient(client.fd());
        return;
    }

    std::size_t pos;
    while ((pos = client.buf().find('\n')) != std::string::npos) {
        std::string line = client.buf().substr(0, pos);
        client.buf().erase(0, pos + 1);
        if (line.empty())
            continue;
        if (client.isUnknown()) {
            if (!_protocol.handleHandshake(client, line)) {
                _removeClient(client.fd());
                return;
            }
            if (client.isAi()) {
                if (!_playerSpawn(client, line)) {
                    _removeClient(client.fd());
                    return;
                }
            } else if (client.isGui())
                _registerGui(client);
        } else {
            if (line.size() > 1024) {
                _removeClient(client.fd());
                return;
            }
            if (client.isGui())
                _protocol.handleGuiCmd(client, line);
            else if (client.cmdQueue().size() < 10)
                client.cmdQueue().push_back(
                    PendingCmd(line, CommandHandler::ticksFor(line)));
        }
    }
}

bool Server::_startIncantation(Client &client, Player &player)
{
    std::vector<int> participants = _commands.checkIncantation(player);

    if (participants.empty()) {
        Protocol::sendRaw(client.fd(), "ko\n");
        client.cmdQueue().erase(client.cmdQueue().begin());
        return false;
    }
    client.cmdQueue()[0].setParticipants(participants);
    Protocol::sendRaw(client.fd(), "Elevation underway\n");
    for (auto &p : _players)
        for (int id : participants)
            if (p.id() == id)
                p.setFrozen(true);
    std::string pic = "pic " + std::to_string(player.x()) + " "
        + std::to_string(player.y()) + " " + std::to_string(player.level());
    for (int id : participants)
        pic += " #" + std::to_string(id);
    pic += "\n";
    _protocol.guiBroadcast(pic);
    return true;
}

void Server::_tickCommands()
{
    for (auto &client : _clients) {
        if (!client.isAi() || client.cmdQueue().empty())
            continue;
        Player *player = _playerByFd(client.fd());
        if (player && player->frozen()
            && client.cmdQueue()[0].cmd() != "Incantation")
            continue;
        if (client.cmdQueue()[0].cmd() == "Incantation"
            && !client.cmdQueue()[0].hasParticipants() && player) {
            if (!_startIncantation(client, *player))
                continue;
        }
        client.cmdQueue()[0].decTicks();
        if (client.cmdQueue()[0].ticksLeft() <= 0) {
            if (client.cmdQueue()[0].cmd() == "Incantation" && player)
                _commands.endIncantation(*player, client.cmdQueue()[0].participants());
            else
                _commands.handleAiCmd(client, client.cmdQueue()[0].cmd());
            client.cmdQueue().erase(client.cmdQueue().begin());
        }
    }
}

void Server::_tickPlayers()
{
    std::vector<int> deadFds;

    for (auto &player : _players) {
        player.decFoodTicks();
        if (player.foodTicks() > 0)
            continue;
        player.inventory().remove(Resource::FOOD);
        player.resetFoodTicks();
        for (auto &client : _clients)
            if (client.isGui())
                _protocol.sendPin(client.fd(), player);
        if (player.inventory().get(Resource::FOOD) <= 0) {
            Protocol::sendRaw(player.fd(), "dead\n");
            _protocol.broadcastPdi(player.id());
            deadFds.push_back(player.fd());
        }
    }
    for (int fd : deadFds)
        _removeClient(fd);
}

void Server::_tickEggs()
{
    for (auto &egg : _eggs) {
        if (egg.hatched())
            continue;
        egg.decTicks();
        if (egg.ticksLeft() <= 0) {
            egg.setHatched(true);
            _protocol.guiBroadcast("eht #" + std::to_string(egg.id()) + "\n");
        }
    }
}

void Server::_tick()
{
    _tickCommands();
    _tickPlayers();
    _tickEggs();
    _respawnCounter++;
    if (_respawnCounter >= 20) {
        _map.respawnResources();
        _respawnCounter = 0;
        for (int y = 0; y < (int)_config.height(); y++)
            for (int x = 0; x < (int)_config.width(); x++)
                _protocol.broadcastBct(x, y);
    }
    _checkVictory();
}

void Server::_checkVictory()
{
    for (auto &teamName : _config.teamNames()) {
        int count = 0;
        for (auto &player : _players)
            if (player.teamName() == teamName && player.level() >= 8)
                count++;
        if (count >= 6) {
            _protocol.guiBroadcast("seg " + teamName + "\n");
            std::cout << "  \033[32m\033[1m[WIN]\033[0m  " << teamName << " wins!\n";
            _running = false;
            return;
        }
    }
}

void Server::run()
{
    _initSocket();
    _spawnInitialEggs();

    while (_running) {
        std::vector<struct pollfd> fds;
        fds.push_back({_serverFd, POLLIN, 0});
        for (auto &client : _clients)
            fds.push_back({client.fd(), POLLIN, 0});
        int timeout_ms = (_config.freq() > 0) ? (1000 / _config.freq()) : 100;
        int ready = poll(fds.data(), fds.size(), timeout_ms);
        if (ready < 0)
            break;
        size_t oldClientCount = _clients.size();
        if (fds[0].revents & POLLIN)
            _acceptClient();
        for (int i = (int)oldClientCount - 1; i >= 0; i--) {
            if (fds[i + 1].revents & POLLIN)
                _handleData(_clients[i]);
        }
        _tick();
    }
}
