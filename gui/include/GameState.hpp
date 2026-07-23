/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** GameState.hpp
*/

#pragma once

#include <string>
#include <vector>
#include <map>
#include <set>
#include <array>
#include <optional>
#include <utility>

class Tile {
    public:
        int get(int index) const { return _counts[index]; }
        void set(int index, int value) { _counts[index] = value; }
        void add(int index, int value) { _counts[index] += value; }

    private:
        std::array<int, 7> _counts{};
};

class Player {
    public:
        int id() const { return _id; }
        void setId(int id) { _id = id; }
        int x() const { return _x; }
        int y() const { return _y; }
        void setPos(int x, int y) { _x = x; _y = y; }
        int orientation() const { return _orientation; }
        void setOrientation(int orientation) { _orientation = orientation; }
        int level() const { return _level; }
        void setLevel(int level) { _level = level; }
        const std::string &team() const { return _team; }
        void setTeam(const std::string &team) { _team = team; }
        const std::array<int, 7> &inventory() const { return _inventory; }
        void setInventory(const std::array<int, 7> &inv) { _inventory = inv; }

    private:
        int _id = 0;
        int _x = 0;
        int _y = 0;
        int _orientation = 1;
        int _level = 1;
        std::string _team;
        std::array<int, 7> _inventory{};
};

class Broadcast {
    public:
        Broadcast(int playerId, const std::string &text)
            : _playerId(playerId), _text(text) {}

        int playerId() const { return _playerId; }
        const std::string &text() const { return _text; }

    private:
        int _playerId;
        std::string _text;
};

class Incantation {
    public:
        Incantation(int x, int y, int level) : _x(x), _y(y), _level(level) {}

        int x() const { return _x; }
        int y() const { return _y; }
        int level() const { return _level; }

    private:
        int _x;
        int _y;
        int _level;
};

class Egg {
    public:
        Egg() = default;
        Egg(int id, int playerId, int x, int y)
            : _id(id), _playerId(playerId), _x(x), _y(y) {}

        int id() const { return _id; }
        int playerId() const { return _playerId; }
        int x() const { return _x; }
        int y() const { return _y; }
        bool ready() const { return _ready; }
        void setReady(bool ready) { _ready = ready; }

    private:
        int _id = 0;
        int _playerId = 0;
        int _x = 0;
        int _y = 0;
        bool _ready = false;
};

class DyingPlayer {
    public:
        DyingPlayer(const Player &player, float timeLeft)
            : _player(player), _timeLeft(timeLeft) {}

        const Player &player() const { return _player; }
        float timeLeft() const { return _timeLeft; }
        void decTime(float dt) { _timeLeft -= dt; }

    private:
        Player _player;
        float _timeLeft = 1.0f;
};

class Hatching {
    public:
        Hatching(int x, int y, float timeLeft) : _x(x), _y(y), _timeLeft(timeLeft) {}

        int x() const { return _x; }
        int y() const { return _y; }
        float timeLeft() const { return _timeLeft; }
        void decTime(float dt) { _timeLeft -= dt; }

    private:
        int _x;
        int _y;
        float _timeLeft = 1.0f;
};

class Expulsion {
    public:
        Expulsion(int x, int y, float timeLeft) : _x(x), _y(y), _timeLeft(timeLeft) {}

        int x() const { return _x; }
        int y() const { return _y; }
        float timeLeft() const { return _timeLeft; }
        void decTime(float dt) { _timeLeft -= dt; }

    private:
        int _x;
        int _y;
        float _timeLeft = 0.6f;
};

class GameState {
    public:
        int width() const { return _width; }
        void setWidth(int width) { _width = width; }
        int height() const { return _height; }
        void setHeight(int height) { _height = height; }
        int timeUnit() const { return _timeUnit; }
        void setTimeUnit(int timeUnit) { _timeUnit = timeUnit; }
        const std::string &winner() const { return _winner; }
        void setWinner(const std::string &winner) { _winner = winner; }

        std::vector<std::string> &teams() { return _teams; }
        const std::vector<std::string> &teams() const { return _teams; }
        std::vector<std::vector<Tile>> &map() { return _map; }
        const std::vector<std::vector<Tile>> &map() const { return _map; }
        std::map<int, Player> &players() { return _players; }
        const std::map<int, Player> &players() const { return _players; }
        std::map<int, Egg> &eggs() { return _eggs; }
        const std::map<int, Egg> &eggs() const { return _eggs; }
        std::map<int, DyingPlayer> &dyingPlayers() { return _dyingPlayers; }
        const std::map<int, DyingPlayer> &dyingPlayers() const { return _dyingPlayers; }
        std::optional<std::pair<int, int>> &selectedTile() { return _selectedTile; }
        const std::optional<std::pair<int, int>> &selectedTile() const { return _selectedTile; }
        std::vector<Broadcast> &broadcasts() { return _broadcasts; }
        const std::vector<Broadcast> &broadcasts() const { return _broadcasts; }
        std::vector<Incantation> &incantations() { return _incantations; }
        const std::vector<Incantation> &incantations() const { return _incantations; }
        std::vector<std::string> &serverMessages() { return _serverMessages; }
        const std::vector<std::string> &serverMessages() const { return _serverMessages; }
        std::vector<Hatching> &hatchings() { return _hatchings; }
        const std::vector<Hatching> &hatchings() const { return _hatchings; }
        std::vector<Expulsion> &expulsions() { return _expulsions; }
        const std::vector<Expulsion> &expulsions() const { return _expulsions; }
        std::set<std::string> &awaitingPrints() { return _awaitingPrints; }
        const std::set<std::string> &awaitingPrints() const { return _awaitingPrints; }

    private:
        int _width = 0;
        int _height = 0;
        int _timeUnit = 0;
        std::vector<std::string> _teams;
        std::vector<std::vector<Tile>> _map;
        std::map<int, Player> _players;
        std::map<int, Egg> _eggs;
        std::map<int, DyingPlayer> _dyingPlayers;
        std::optional<std::pair<int, int>> _selectedTile;
        std::vector<Broadcast> _broadcasts;
        std::vector<Incantation> _incantations;
        std::vector<std::string> _serverMessages;
        std::vector<Hatching> _hatchings;
        std::vector<Expulsion> _expulsions;
        std::set<std::string> _awaitingPrints;
        std::string _winner;
};
