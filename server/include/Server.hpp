/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Server.hpp
*/

#pragma once

#include <vector>
#include <string>
#include "Config.hpp"
#include "Map.hpp"
#include "Player.hpp"
#include "Protocol.hpp"
#include "Commands.hpp"

enum class ClientType {
    UNKNOWN,
    GUI,
    AI
};

class PendingCmd {
    public:
        PendingCmd(const std::string &cmd, int ticks)
            : _cmd(cmd), _ticksLeft(ticks) {}

        const std::string &cmd() const { return _cmd; }
        int ticksLeft() const { return _ticksLeft; }
        void decTicks() { _ticksLeft--; }
        const std::vector<int> &participants() const { return _participants; }
        void setParticipants(const std::vector<int> &p) { _participants = p; }
        bool hasParticipants() const { return !_participants.empty(); }

    private:
        std::string _cmd;
        int _ticksLeft;
        std::vector<int> _participants;
};

class Client {
    public:
        explicit Client(int fd) : _fd(fd) {}

        int fd() const { return _fd; }
        ClientType type() const { return _type; }
        void setType(ClientType type) { _type = type; }
        bool isGui() const { return _type == ClientType::GUI; }
        bool isAi() const { return _type == ClientType::AI; }
        bool isUnknown() const { return _type == ClientType::UNKNOWN; }
        std::string &buf() { return _buf; }
        std::vector<PendingCmd> &cmdQueue() { return _cmdQueue; }

    private:
        int _fd;
        ClientType _type = ClientType::UNKNOWN;
        std::string _buf;
        std::vector<PendingCmd> _cmdQueue;
};

class Egg {
    public:
        int id() const { return _id; }
        void setId(int id) { _id = id; }
        int playerId() const { return _playerId; }
        void setPlayerId(int playerId) { _playerId = playerId; }
        int x() const { return _x; }
        int y() const { return _y; }
        void setPos(int x, int y) { _x = x; _y = y; }
        const std::string &teamName() const { return _teamName; }
        void setTeamName(const std::string &name) { _teamName = name; }
        int ticksLeft() const { return _ticksLeft; }
        void setTicksLeft(int ticks) { _ticksLeft = ticks; }
        void decTicks() { _ticksLeft--; }
        bool hatched() const { return _hatched; }
        void setHatched(bool hatched) { _hatched = hatched; }

    private:
        int _id = 0;
        int _playerId = -1;
        int _x = 0;
        int _y = 0;
        std::string _teamName;
        int _ticksLeft = 0;
        bool _hatched = false;
};

class Server {
    public:
        explicit Server(const Config &config);
        ~Server();

        void run();

    private:
        void _initSocket();
        void _acceptClient();
        void _removeClient(int fd);
        void _handleData(Client &client);
        bool _playerSpawn(Client &client, const std::string &line);
        int _availableSlots(const std::string &team) const;
        void _registerGui(Client &client);
        void _tick();
        void _tickCommands();
        void _tickPlayers();
        void _tickEggs();
        bool _startIncantation(Client &client, Player &player);
        void _checkVictory();
        void _spawnInitialEggs();
        Player *_playerByFd(int fd);

        Config _config;
        Map _map;
        std::vector<Client> _clients;
        std::vector<Player> _players;
        std::vector<Egg> _eggs;
        int _serverFd = -1;
        int _nextEggId = 0;
        int _nextId = 0;
        int _respawnCounter = 0;
        bool _running = true;
        Protocol _protocol;
        CommandHandler _commands;
};
