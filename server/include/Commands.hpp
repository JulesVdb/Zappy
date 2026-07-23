/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1 [SSH: gonza-vps]
** File description:
** Commands.hpp
*/

#pragma once

#include <string>
#include <vector>
#include <array>
#include "Player.hpp"
#include "Map.hpp"
#include "Config.hpp"
#include "Resource.hpp"

class Client;
class Egg;
class Protocol;

class IncantationReq {
    public:
        IncantationReq(int nbPlayers, int linemate, int deraumere, int sibur,
            int mendiane, int phiras, int thystame)
            : _nbPlayers(nbPlayers),
              _stones{0, linemate, deraumere, sibur, mendiane, phiras, thystame} {}

        int players() const { return _nbPlayers; }
        int get(Resource resource) const
        {
            return _stones[static_cast<int>(resource)];
        }

    private:
        int _nbPlayers;
        std::array<int, Resources::COUNT> _stones;
};

class CommandHandler {
    public:
        CommandHandler(std::vector<Player> &players, Map &map,
            std::vector<Client> &clients, std::vector<Egg> &eggs,
            int &nextEggId, Protocol &protocol);

        static int ticksFor(const std::string &cmd);
        static const IncantationReq &requirement(int level);

        void handleAiCmd(Client &client, const std::string &line);
        std::vector<int> checkIncantation(Player &player);
        void endIncantation(Player &player, const std::vector<int> &participants);

    private:
        std::string _forward(Player &player);
        std::string _right(Player &player);
        std::string _left(Player &player);
        std::string _take(Player &player, const std::string &obj);
        std::string _set(Player &player, const std::string &obj);
        std::string _look(Player &player);
        void _broadcast(Player &sender, const std::string &msg);
        std::string _eject(Player &player);
        std::string _fork(Player &player);
        std::string _tileContent(int x, int y);
        void _notifyGuiResource(const Player &player, const std::string &code,
            Resource resource);

        std::vector<Player> &_players;
        Map &_map;
        std::vector<Client> &_clients;
        std::vector<Egg> &_eggs;
        int &_nextEggId;
        Protocol &_protocol;
};
