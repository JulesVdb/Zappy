/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1 [SSH: gonza-vps]
** File description:
** Commands.cpp
*/

#include <cmath>
#include <iostream>
#include "Commands.hpp"
#include "Protocol.hpp"
#include "Server.hpp"

CommandHandler::CommandHandler(std::vector<Player> &players, Map &map,
    std::vector<Client> &clients, std::vector<Egg> &eggs,
    int &nextEggId, Protocol &protocol)
    : _players(players), _map(map), _clients(clients), _eggs(eggs),
      _nextEggId(nextEggId), _protocol(protocol)
{
}

int CommandHandler::ticksFor(const std::string &cmd)
{
    if (cmd == "Incantation")
        return 300;
    if (cmd == "Fork")
        return 42;
    if (cmd == "Inventory")
        return 1;
    if (cmd == "Connect_nbr")
        return 0;
    return 7;
}

const IncantationReq &CommandHandler::requirement(int level)
{
    static const IncantationReq TABLE[7] = {
        {1, 1, 0, 0, 0, 0, 0},
        {2, 1, 1, 1, 0, 0, 0},
        {2, 2, 0, 1, 0, 2, 0},
        {4, 1, 1, 2, 0, 1, 0},
        {4, 1, 2, 1, 3, 0, 0},
        {6, 1, 2, 3, 0, 1, 0},
        {6, 2, 2, 2, 2, 2, 1},
    };
    return TABLE[level - 1];
}

std::string CommandHandler::_forward(Player &player)
{
    player.moveForward(_map);
    return "ok\n";
}

std::string CommandHandler::_right(Player &player)
{
    player.turnRight();
    return "ok\n";
}

std::string CommandHandler::_left(Player &player)
{
    player.turnLeft();
    return "ok\n";
}

std::string CommandHandler::_take(Player &player, const std::string &obj)
{
    Resource resource;

    if (!Resources::fromString(obj, resource))
        return "ko\n";
    Tile &tile = _map.getTile(player.x(), player.y());
    if (!tile.remove(resource))
        return "ko\n";
    player.inventory().add(resource);
    return "ok\n";
}

std::string CommandHandler::_set(Player &player, const std::string &obj)
{
    Resource resource;

    if (!Resources::fromString(obj, resource))
        return "ko\n";
    if (!player.inventory().remove(resource))
        return "ko\n";
    _map.getTile(player.x(), player.y()).add(resource);
    return "ok\n";
}

std::string CommandHandler::_tileContent(int x, int y)
{
    std::string res;

    for (auto &player : _players)
        if (player.x() == x && player.y() == y)
            res += "player ";
    Tile &tile = _map.getTile(x, y);
    for (Resource resource : Resources::all())
        for (int i = 0; i < tile.get(resource); i++)
            res += Resources::name(resource) + " ";
    if (!res.empty() && res.back() == ' ')
        res.pop_back();
    return res;
}

std::string CommandHandler::_look(Player &player)
{
    int fx = 0, fy = 0, sx = 0, sy = 0;

    switch (player.orientation()) {
        case NORTH: fy = -1; sx =  1; break;
        case SOUTH: fy =  1; sx = -1; break;
        case EAST:  fx =  1; sy =  1; break;
        case WEST:  fx = -1; sy = -1; break;
    }
    std::string res = "[";
    bool first = true;
    for (int i = 0; i <= player.level(); i++) {
        for (int j = -i; j <= i; j++) {
            if (!first)
                res += ", ";
            first = false;
            int tx = _map.wrap(player.x() + i * fx + j * sx, _map.getWidth());
            int ty = _map.wrap(player.y() + i * fy + j * sy, _map.getHeight());
            res += _tileContent(tx, ty);
        }
    }
    res += "]\n";
    return res;
}

void CommandHandler::_broadcast(Player &sender, const std::string &msg)
{
    for (auto &player : _players) {
        if (player.fd() == sender.fd())
            continue;
        if (player.x() == sender.x() && player.y() == sender.y()) {
            Protocol::sendRaw(player.fd(), "message 0, " + msg + "\n");
            continue;
        }
        double dx = player.x() - sender.x();
        double dy = player.y() - sender.y();
        if (dx > _map.getWidth() / 2.0) dx -= _map.getWidth();
        if (dx < -_map.getWidth() / 2.0) dx += _map.getWidth();
        if (dy > _map.getHeight() / 2.0) dy -= _map.getHeight();
        if (dy < -_map.getHeight() / 2.0) dy += _map.getHeight();
        double angle = atan2(dx, dy);
        int sector = ((int)round(angle / (M_PI / 4.0)) % 8 + 8) % 8;
        int dir = (sector + (player.orientation() - 1) * 2) % 8 + 1;
        Protocol::sendRaw(player.fd(), "message " + std::to_string(dir)
            + ", " + msg + "\n");
    }
    _protocol.guiBroadcast("pbc #" + std::to_string(sender.id()) + " " + msg + "\n");
}

std::string CommandHandler::_eject(Player &player)
{
    bool ejected = false;
    int dx = 0, dy = 0, K = 0;

    switch (player.orientation()) {
        case NORTH: dy = -1; K = 5; break;
        case SOUTH: dy =  1; K = 1; break;
        case EAST:  dx =  1; K = 7; break;
        case WEST:  dx = -1; K = 3; break;
    }
    for (auto &other : _players) {
        if (other.fd() == player.fd())
            continue;
        if (other.x() == player.x() && other.y() == player.y()) {
            other.setPos(_map.wrap(other.x() + dx, _map.getWidth()),
                _map.wrap(other.y() + dy, _map.getHeight()));
            Protocol::sendRaw(other.fd(), "eject: " + std::to_string(K) + "\n");
            _protocol.broadcastPpo(other);
            ejected = true;
        }
    }
    auto it = _eggs.begin();
    while (it != _eggs.end()) {
        if (it->x() == player.x() && it->y() == player.y()) {
            _protocol.guiBroadcast("edi #" + std::to_string(it->id()) + "\n");
            it = _eggs.erase(it);
            ejected = true;
        } else {
            ++it;
        }
    }
    _protocol.guiBroadcast("pex #" + std::to_string(player.id()) + "\n");
    return ejected ? "ok\n" : "ko\n";
}

std::string CommandHandler::_fork(Player &player)
{
    Egg egg;

    egg.setId(++_nextEggId);
    egg.setPlayerId(player.id());
    egg.setPos(player.x(), player.y());
    egg.setTeamName(player.teamName());
    egg.setTicksLeft(600);
    egg.setHatched(false);
    _eggs.push_back(egg);
    _protocol.guiBroadcast("pfk #" + std::to_string(player.id()) + "\n");
    _protocol.guiBroadcast("enw #" + std::to_string(egg.id()) + " #"
        + std::to_string(player.id()) + " " + std::to_string(egg.x())
        + " " + std::to_string(egg.y()) + "\n");
    return "ok\n";
}

void CommandHandler::_notifyGuiResource(const Player &player,
    const std::string &code, Resource resource)
{
    for (auto &client : _clients) {
        if (!client.isGui())
            continue;
        Protocol::sendRaw(client.fd(), code + " #" + std::to_string(player.id())
            + " " + std::to_string(Resources::index(resource)) + "\n");
        _protocol.sendBct(client.fd(), player.x(), player.y());
        _protocol.sendPin(client.fd(), player);
    }
}

void CommandHandler::handleAiCmd(Client &client, const std::string &line)
{
    Player *player = nullptr;

    for (auto &candidate : _players)
        if (candidate.fd() == client.fd()) {
            player = &candidate;
            break;
        }
    if (!player)
        return;
    if (line == "Inventory") {
        _protocol.sendInventory(client.fd(), *player);
    } else if (line == "Connect_nbr") {
        int available = 0;
        for (const auto &egg : _eggs)
            if (egg.hatched() && egg.teamName() == player->teamName())
                available++;
        _protocol.sendConnectNbr(client.fd(), available);
    } else if (line == "Forward") {
        Protocol::sendRaw(client.fd(), _forward(*player));
        _protocol.broadcastPpo(*player);
    } else if (line == "Right") {
        Protocol::sendRaw(client.fd(), _right(*player));
        _protocol.broadcastPpo(*player);
    } else if (line == "Left") {
        Protocol::sendRaw(client.fd(), _left(*player));
        _protocol.broadcastPpo(*player);
    } else if (line.substr(0, 5) == "Take ") {
        std::string obj = line.substr(5);
        std::string res = _take(*player, obj);
        Protocol::sendRaw(client.fd(), res);
        Resource resource;
        if (res == "ok\n" && Resources::fromString(obj, resource))
            _notifyGuiResource(*player, "pgt", resource);
    } else if (line.substr(0, 4) == "Set ") {
        std::string obj = line.substr(4);
        std::string res = _set(*player, obj);
        Protocol::sendRaw(client.fd(), res);
        Resource resource;
        if (res == "ok\n" && Resources::fromString(obj, resource))
            _notifyGuiResource(*player, "pdr", resource);
    } else if (line == "Look") {
        Protocol::sendRaw(client.fd(), _look(*player));
    } else if (line.substr(0, 10) == "Broadcast ") {
        _broadcast(*player, line.substr(10));
        Protocol::sendRaw(client.fd(), "ok\n");
    } else if (line == "Eject") {
        Protocol::sendRaw(client.fd(), _eject(*player));
    } else if (line == "Fork") {
        Protocol::sendRaw(client.fd(), _fork(*player));
    } else {
        std::cout << "  \033[35m\033[1m[CMD]\033[0m unknown: " << line
                  << "   fd=" << client.fd() << "\n";
    }
}

std::vector<int> CommandHandler::checkIncantation(Player &player)
{
    if (player.level() < 1 || player.level() > 7)
        return {};
    const IncantationReq &req = requirement(player.level());
    Tile &tile = _map.getTile(player.x(), player.y());

    for (Resource resource : Resources::all())
        if (tile.get(resource) < req.get(resource))
            return {};
    std::vector<int> participants;
    for (auto &other : _players)
        if (other.x() == player.x() && other.y() == player.y()
            && other.level() == player.level())
            participants.push_back(other.id());
    if ((int)participants.size() < req.players())
        return {};
    return participants;
}

void CommandHandler::endIncantation(Player &player,
    const std::vector<int> &participants)
{
    std::vector<int> check = checkIncantation(player);
    bool success = !check.empty();

    _protocol.guiBroadcast("pie " + std::to_string(player.x()) + " "
        + std::to_string(player.y()) + " " + (success ? "ok" : "ko") + "\n");
    for (auto &other : _players)
        for (int id : participants)
            if (other.id() == id) {
                other.setFrozen(false);
                if (success)
                    Protocol::sendRaw(other.fd(), "Current level: "
                        + std::to_string(player.level() + 1) + "\n");
                else
                    Protocol::sendRaw(other.fd(), "ko\n");
                break;
            }
    if (!success)
        return;
    const IncantationReq &req = requirement(player.level());
    Tile &tile = _map.getTile(player.x(), player.y());
    for (Resource resource : Resources::all())
        tile.remove(resource, req.get(resource));
    _protocol.broadcastBct(player.x(), player.y());
    for (auto &other : _players)
        for (int id : participants)
            if (other.id() == id) {
                other.levelUp();
                _protocol.broadcastPlv(other);
            }
}
