/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Protocol.cpp
*/

#include <sstream>
#include <iostream>
#include <sys/socket.h>
#include "Protocol.hpp"
#include "Server.hpp"

Protocol::Protocol(std::vector<Client> &clients, std::vector<Player> &players,
    Config &config, Map &map)
    : _clients(clients), _players(players), _config(config), _map(map)
{
}

void Protocol::sendRaw(int fd, const std::string &msg)
{
    if (fd < 0)
        return;
    send(fd, msg.c_str(), msg.size(), MSG_NOSIGNAL);
}

void Protocol::guiBroadcast(const std::string &msg)
{
    for (auto &client : _clients)
        if (client.isGui())
            sendRaw(client.fd(), msg);
}

std::string Protocol::_formatBct(int x, int y)
{
    Tile &tile = _map.getTile(x, y);
    std::ostringstream ss;

    ss << "bct " << x << " " << y;
    for (Resource resource : Resources::all())
        ss << " " << tile.get(resource);
    ss << "\n";
    return ss.str();
}

Player *Protocol::_findPlayer(int id)
{
    for (auto &player : _players)
        if (player.id() == id)
            return &player;
    return nullptr;
}

void Protocol::sendWelcome(int fd)
{
    sendRaw(fd, "WELCOME\n");
}

void Protocol::sendPnw(int fd, const Player &player)
{
    std::string msg = "pnw #" + std::to_string(player.id()) + " "
        + std::to_string(player.x()) + " " + std::to_string(player.y()) + " "
        + std::to_string(player.orientation()) + " "
        + std::to_string(player.level()) + " " + player.teamName() + "\n";
    sendRaw(fd, msg);
}

void Protocol::sendBct(int fd, int x, int y)
{
    sendRaw(fd, _formatBct(x, y));
}

void Protocol::broadcastBct(int x, int y)
{
    guiBroadcast(_formatBct(x, y));
}

void Protocol::broadcastPdi(int playerId)
{
    guiBroadcast("pdi #" + std::to_string(playerId) + "\n");
}

void Protocol::sendGuiInit(Client &client)
{
    sendRaw(client.fd(), "msz " + std::to_string(_config.width())
        + " " + std::to_string(_config.height()) + "\n");
    for (const auto &team : _config.teamNames())
        sendRaw(client.fd(), "tna " + team + "\n");
    sendRaw(client.fd(), "sgt " + std::to_string(_config.freq()) + "\n");
    for (int y = 0; y < (int)_config.height(); y++)
        for (int x = 0; x < (int)_config.width(); x++)
            sendBct(client.fd(), x, y);
}

void Protocol::sendAiHandshake(int fd, int slots)
{
    sendRaw(fd, std::to_string(slots) + "\n");
    sendRaw(fd, std::to_string(_config.width()) + " "
        + std::to_string(_config.height()) + "\n");
}

bool Protocol::handleHandshake(Client &client, const std::string &line)
{
    if (line == "GRAPHIC") {
        client.setType(ClientType::GUI);
        std::cout << "  \033[36m\033[1m[GUI]\033[0m connected   fd="
                  << client.fd() << "\n";
        sendGuiInit(client);
        return true;
    }
    if (_config.hasTeam(line)) {
        client.setType(ClientType::AI);
        std::cout << "  \033[33m\033[1m[AI]\033[0m  team=" << line
                  << "   fd=" << client.fd() << "\n";
        return true;
    }
    std::cout << "  \033[31m\033[1m[?]\033[0m   unknown: " << line
              << "   fd=" << client.fd() << "\n";
    sendRaw(client.fd(), "ko\n");
    return false;
}

void Protocol::broadcastPnw(const Player &player)
{
    std::string msg = "pnw #" + std::to_string(player.id()) + " "
        + std::to_string(player.x()) + " " + std::to_string(player.y()) + " "
        + std::to_string(player.orientation()) + " "
        + std::to_string(player.level()) + " " + player.teamName() + "\n";
    guiBroadcast(msg);
}

void Protocol::sendPpo(int fd, const Player &player)
{
    sendRaw(fd, "ppo #" + std::to_string(player.id()) + " "
        + std::to_string(player.x()) + " " + std::to_string(player.y()) + " "
        + std::to_string(player.orientation()) + "\n");
}

void Protocol::broadcastPpo(const Player &player)
{
    for (auto &client : _clients)
        if (client.isGui())
            sendPpo(client.fd(), player);
}

void Protocol::sendPlv(int fd, const Player &player)
{
    sendRaw(fd, "plv #" + std::to_string(player.id()) + " "
        + std::to_string(player.level()) + "\n");
}

void Protocol::broadcastPlv(const Player &player)
{
    for (auto &client : _clients)
        if (client.isGui())
            sendPlv(client.fd(), player);
}

void Protocol::sendPin(int fd, const Player &player)
{
    std::ostringstream ss;
    ss << "pin #" << player.id() << " " << player.x() << " " << player.y();
    for (Resource resource : Resources::all())
        ss << " " << player.inventory().get(resource);
    ss << "\n";
    sendRaw(fd, ss.str());
}

void Protocol::sendInventory(int fd, const Player &player)
{
    std::ostringstream ss;
    bool first = true;

    ss << "[";
    for (Resource resource : Resources::all()) {
        if (!first)
            ss << ", ";
        first = false;
        ss << Resources::name(resource) << " "
           << player.inventory().get(resource);
    }
    ss << "]\n";
    sendRaw(fd, ss.str());
}

void Protocol::sendConnectNbr(int fd, int count)
{
    sendRaw(fd, std::to_string(count) + "\n");
}

void Protocol::handleGuiCmd(Client &client, const std::string &line)
{
    if (line == "sgt") {
        sendRaw(client.fd(), "sgt " + std::to_string(_config.freq()) + "\n");
        return;
    }
    if (line == "msz") {
        sendRaw(client.fd(), "msz " + std::to_string(_config.width())
            + " " + std::to_string(_config.height()) + "\n");
        return;
    }
    if (line == "tna") {
        for (const auto &team : _config.teamNames())
            sendRaw(client.fd(), "tna " + team + "\n");
        return;
    }
    if (line == "mct") {
        for (int y = 0; y < (int)_config.height(); y++)
            for (int x = 0; x < (int)_config.width(); x++)
                sendBct(client.fd(), x, y);
        return;
    }
    if (line.size() > 4 && line.substr(0, 4) == "sst ") {
        try {
            int freq = std::stoi(line.substr(4));
            if (freq > 0 && freq <= 10000) {
                _config.setFreq(static_cast<unsigned int>(freq));
                sendRaw(client.fd(), "sst " + std::to_string(_config.freq()) + "\n");
            } else {
                sendRaw(client.fd(), "sbp\n");
            }
        } catch (...) {
            sendRaw(client.fd(), "sbp\n");
        }
        return;
    }
    if (line.size() > 4 && line.substr(0, 4) == "bct ") {
        std::istringstream ss(line.substr(4));
        int x, y;
        if (!(ss >> x >> y) || x < 0 || x >= (int)_config.width()
            || y < 0 || y >= (int)_config.height()) {
            sendRaw(client.fd(), "sbp\n");
            return;
        }
        sendBct(client.fd(), x, y);
        return;
    }
    if (line.size() >= 4 && (line.substr(0, 4) == "ppo " || line.substr(0, 4) == "plv "
        || line.substr(0, 4) == "pin ")) {
        if (line.size() < 6) { sendRaw(client.fd(), "sbp\n"); return; }
        std::string idStr = line.substr(5);
        if (!idStr.empty() && idStr[0] == '#') idStr = idStr.substr(1);
        int id;
        try { id = std::stoi(idStr); } catch (...) { sendRaw(client.fd(), "sbp\n"); return; }
        Player *player = _findPlayer(id);
        if (!player) { sendRaw(client.fd(), "sbp\n"); return; }
        if (line.substr(0, 4) == "ppo ") sendPpo(client.fd(), *player);
        else if (line.substr(0, 4) == "plv ") sendPlv(client.fd(), *player);
        else sendPin(client.fd(), *player);
        return;
    }
    sendRaw(client.fd(), "suc\n");
}
