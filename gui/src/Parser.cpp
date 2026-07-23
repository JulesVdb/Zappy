/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Parser.cpp
*/

#include "Parser.hpp"
#include <stdexcept>
#include <algorithm>
#include <array>
#include <iostream>

int Parser::parseId(const std::string &sid)
{
    if (sid.size() < 2 || sid[0] != '#')
        throw std::invalid_argument("bad id: " + sid);
    return std::stoi(sid.substr(1));
}

void Parser::feed(const std::string &data, GameState &state)
{
    _buffer += data;

    std::size_t pos;
    while ((pos = _buffer.find('\n')) != std::string::npos) {
        std::string line = _buffer.substr(0, pos);
        _buffer.erase(0, pos + 1);
        if (line.empty())
            continue;
        try {
            parseLine(line, state);
        } catch (const std::exception &) {
        }
    }
    if (_buffer.size() > 65536)
        _buffer.clear();
}

void Parser::parseLine(const std::string &line, GameState &state)
{
    std::istringstream ss(line);
    std::string cmd;
    ss >> cmd;

    if      (cmd == "msz") parseMsz(ss, state);
    else if (cmd == "bct") parseBct(ss, state);
    else if (cmd == "tna") parseTna(ss, state);
    else if (cmd == "pnw") parsePnw(ss, state);
    else if (cmd == "ppo") parsePpo(ss, state);
    else if (cmd == "plv") parsePlv(ss, state);
    else if (cmd == "pdi") parsePdi(ss, state);
    else if (cmd == "enw") parseEnw(ss, state);
    else if (cmd == "ebo") parseEbo(ss, state);
    else if (cmd == "eht") parseEht(ss, state);
    else if (cmd == "edi") parseEdi(ss, state);
    else if (cmd == "sgt") parseSgt(ss, state);
    else if (cmd == "sst") parseSst(ss, state);
    else if (cmd == "seg") parseSeg(ss, state);
    else if (cmd == "pgt") parsePgt(ss, state);
    else if (cmd == "pdr") parsePdr(ss, state);
    else if (cmd == "pin") parsePin(ss, state);
    else if (cmd == "pbc") parsePbc(ss, state);
    else if (cmd == "pic") parsePic(ss, state);
    else if (cmd == "pie") parsePie(ss, state);
    else if (cmd == "pex") parsePex(ss, state);
    else if (cmd == "pfk") parsePfk(ss, state);
    else if (cmd == "smg") parseSmg(ss, state);
    else
        std::cerr << "[Parser] unknown command: " << cmd << "\n";
}

void Parser::parseMsz(std::istringstream &ss, GameState &state)
{
    int w, h;
    if (!(ss >> w >> h) || w <= 0 || h <= 0)
        return;
    state.setWidth(w);
    state.setHeight(h);
    state.map().assign(state.height(), std::vector<Tile>(state.width()));
}

void Parser::parseBct(std::istringstream &ss, GameState &state)
{
    int x, y;
    if (!(ss >> x >> y))
        return;
    if (y < 0 || y >= static_cast<int>(state.map().size()))
        return;
    if (x < 0 || x >= static_cast<int>(state.map()[y].size()))
        return;
    Tile &tile = state.map()[y][x];
    for (int i = 0; i < 7; i++) {
        int value;
        if (!(ss >> value))
            return;
        tile.set(i, value);
    }
}

void Parser::parseTna(std::istringstream &ss, GameState &state)
{
    std::string name;
    if (!(ss >> name))
        return;
    if (std::find(state.teams().begin(), state.teams().end(), name)
        == state.teams().end()) {
        state.teams().push_back(name);
        std::sort(state.teams().begin(), state.teams().end());
    }
}

void Parser::parsePnw(std::istringstream &ss, GameState &state)
{
    std::string sid, team;
    int x, y, orientation, level;
    if (!(ss >> sid >> x >> y >> orientation >> level >> team))
        return;
    Player p;
    p.setId(parseId(sid));
    p.setPos(x, y);
    p.setOrientation(orientation);
    p.setLevel(level);
    p.setTeam(team);
    state.players()[p.id()] = p;
}

void Parser::parsePpo(std::istringstream &ss, GameState &state)
{
    std::string sid;
    int x, y, o;
    if (!(ss >> sid >> x >> y >> o))
        return;
    int id = parseId(sid);
    if (state.players().count(id)) {
        state.players()[id].setPos(x, y);
        state.players()[id].setOrientation(o);
    }
    if (state.awaitingPrints().erase("ppo" + sid)) {
        static const char *dir[5] = {"?", "Nord", "Est", "Sud", "Ouest"};
        std::cout << sid << " (" << x << ", " << y << ") "
                  << "orientation " << o
                  << " (" << dir[(o >= 1 && o <= 4) ? o : 0] << ")\n";
    }
}

void Parser::parsePlv(std::istringstream &ss, GameState &state)
{
    std::string sid;
    int level;
    if (!(ss >> sid >> level))
        return;
    int id = parseId(sid);
    if (state.players().count(id))
        state.players()[id].setLevel(level);
    if (state.awaitingPrints().erase("plv" + sid))
        std::cout << sid << " : niveau " << level << "\n";
}

void Parser::parsePdi(std::istringstream &ss, GameState &state)
{
    std::string sid;
    if (!(ss >> sid))
        return;
    int id = parseId(sid);
    auto it = state.players().find(id);
    if (it != state.players().end()) {
        state.dyingPlayers().insert_or_assign(id, DyingPlayer(it->second, 1.0f));
        state.players().erase(it);
    }
}

void Parser::parseEnw(std::istringstream &ss, GameState &state)
{
    std::string seid, snid;
    int x, y;
    if (!(ss >> seid >> snid >> x >> y))
        return;
    Egg egg(parseId(seid), parseId(snid), x, y);
    state.eggs()[egg.id()] = egg;
}

void Parser::parseEbo(std::istringstream &ss, GameState &state)
{
    std::string seid;
    if (!(ss >> seid))
        return;
    auto it = state.eggs().find(parseId(seid));
    if (it != state.eggs().end()) {
        state.hatchings().push_back(
            Hatching(it->second.x(), it->second.y(), 1.0f));
        state.eggs().erase(it);
    }
}

void Parser::parseEht(std::istringstream &ss, GameState &state)
{
    std::string seid;
    if (!(ss >> seid))
        return;
    auto it = state.eggs().find(parseId(seid));
    if (it != state.eggs().end())
        it->second.setReady(true);
}

void Parser::parseEdi(std::istringstream &ss, GameState &state)
{
    std::string seid;
    if (!(ss >> seid))
        return;
    state.eggs().erase(parseId(seid));
}

void Parser::parseSgt(std::istringstream &ss, GameState &state)
{
    int timeUnit;
    if (!(ss >> timeUnit))
        return;
    state.setTimeUnit(timeUnit);
    if (state.awaitingPrints().erase("sgt"))
        std::cout << "frequence actuelle : " << state.timeUnit() << "\n";
}

void Parser::parseSst(std::istringstream &ss, GameState &state)
{
    int timeUnit;
    if (!(ss >> timeUnit))
        return;
    state.setTimeUnit(timeUnit);
}

void Parser::parseSeg(std::istringstream &ss, GameState &state)
{
    std::string team;
    ss >> team;
    state.setWinner(team);
}

void Parser::parsePgt(std::istringstream &ss, GameState &state)
{
    std::string sid;
    int i;

    if (!(ss >> sid >> i) || i < 0 || i > 6)
        return;
    auto it = state.players().find(parseId(sid));
    if (it == state.players().end())
        return;
    const Player &p = it->second;
    if (p.y() < 0 || p.y() >= static_cast<int>(state.map().size()))
        return;
    if (p.x() < 0 || p.x() >= static_cast<int>(state.map()[p.y()].size()))
        return;
    Tile &tile = state.map()[p.y()][p.x()];
    if (tile.get(i) > 0)
        tile.set(i, tile.get(i) - 1);
}

void Parser::parsePdr(std::istringstream &ss, GameState &state)
{
    std::string sid;
    int i;

    if (!(ss >> sid >> i) || i < 0 || i > 6)
        return;
    auto it = state.players().find(parseId(sid));
    if (it == state.players().end())
        return;
    const Player &p = it->second;
    if (p.y() < 0 || p.y() >= static_cast<int>(state.map().size()))
        return;
    if (p.x() < 0 || p.x() >= static_cast<int>(state.map()[p.y()].size()))
        return;
    state.map()[p.y()][p.x()].add(i, 1);
}

void Parser::parsePin(std::istringstream &ss, GameState &state)
{
    std::string sid;
    int x, y;
    std::array<int, 7> inv = {};

    if (!(ss >> sid >> x >> y))
        return;
    for (int i = 0; i < 7; i++)
        if (!(ss >> inv[i]))
            return;
    auto it = state.players().find(parseId(sid));
    if (it == state.players().end())
        return;
    it->second.setPos(x, y);
    it->second.setInventory(inv);

    if (state.awaitingPrints().erase("pin" + sid)) {
        static const char *names[7] = {
            "food", "linemate", "deraumere", "sibur",
            "mendiane", "phiras", "thystame"
        };
        std::cout << "[inventory] " << sid << " (" << x << ", " << y << ") :";
        for (int i = 0; i < 7; i++)
            std::cout << " " << names[i] << "=" << inv[i];
        std::cout << "\n";
    }
}

void Parser::parsePbc(std::istringstream &ss, GameState &state)
{
    std::string sid;
    if (!(ss >> sid))
        return;
    std::string text;
    std::getline(ss, text);
    if (!text.empty() && text.front() == ' ')
        text.erase(0, 1);
    state.broadcasts().push_back(Broadcast(parseId(sid), text));
    if (state.broadcasts().size() > MAX_LOG)
        state.broadcasts().erase(state.broadcasts().begin());
}

void Parser::parsePic(std::istringstream &ss, GameState &state)
{
    int x, y, level;
    if (!(ss >> x >> y >> level))
        return;
    state.incantations().push_back(Incantation(x, y, level));
}

void Parser::parsePie(std::istringstream &ss, GameState &state)
{
    int x, y;
    if (!(ss >> x >> y))
        return;
    auto &incantations = state.incantations();
    incantations.erase(
        std::remove_if(incantations.begin(), incantations.end(),
            [x, y](const Incantation &inc) {
                return inc.x() == x && inc.y() == y;
            }),
        incantations.end());
}

void Parser::parsePex(std::istringstream &ss, GameState &state)
{
    std::string sid;
    if (!(ss >> sid))
        return;
    auto it = state.players().find(parseId(sid));
    if (it != state.players().end())
        state.expulsions().push_back(
            Expulsion(it->second.x(), it->second.y(), 0.6f));
}

void Parser::parsePfk(std::istringstream &ss, GameState &state)
{
    std::string sid;
    if (!(ss >> sid))
        return;
    auto it = state.players().find(parseId(sid));
    if (it != state.players().end())
        state.hatchings().push_back(
            Hatching(it->second.x(), it->second.y(), 1.0f));
}

void Parser::parseSmg(std::istringstream &ss, GameState &state)
{
    std::string text;
    std::getline(ss, text);
    if (!text.empty() && text.front() == ' ')
        text.erase(0, 1);
    if (text.empty())
        return;
    state.serverMessages().push_back(text);
    if (state.serverMessages().size() > MAX_LOG)
        state.serverMessages().erase(state.serverMessages().begin());
}
