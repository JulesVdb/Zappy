/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Protocol.hpp
*/

#pragma once

#include <string>
#include <vector>
#include "Config.hpp"
#include "Map.hpp"
#include "Player.hpp"

class Client;

class Protocol {
    public:
        Protocol(std::vector<Client> &clients, std::vector<Player> &players,
            Config &config, Map &map);

        static void sendRaw(int fd, const std::string &msg);

        void sendWelcome(int fd);
        bool handleHandshake(Client &client, const std::string &line);
        void sendGuiInit(Client &client);
        void sendAiHandshake(int fd, int slots);

        void sendBct(int fd, int x, int y);
        void sendPnw(int fd, const Player &player);
        void sendPpo(int fd, const Player &player);
        void sendPlv(int fd, const Player &player);
        void sendPin(int fd, const Player &player);
        void sendInventory(int fd, const Player &player);
        void sendConnectNbr(int fd, int count);

        void broadcastBct(int x, int y);
        void broadcastPdi(int playerId);
        void broadcastPnw(const Player &player);
        void broadcastPpo(const Player &player);
        void broadcastPlv(const Player &player);
        void guiBroadcast(const std::string &msg);

        void handleGuiCmd(Client &client, const std::string &line);

    private:
        std::string _formatBct(int x, int y);
        Player *_findPlayer(int id);

        std::vector<Client> &_clients;
        std::vector<Player> &_players;
        Config &_config;
        Map &_map;
};
