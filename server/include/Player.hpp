/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1 [SSH: gonza-vps]
** File description:
** Player.hpp
*/

#pragma once

#include <string>
#include <array>
#include "Resource.hpp"
#include "Map.hpp"

enum Orientation {
    NORTH = 1,
    EAST = 2,
    SOUTH = 3,
    WEST = 4
};

class Inventory {
    public:
        int get(Resource resource) const
        {
            return _counts[static_cast<int>(resource)];
        }

        void add(Resource resource, int amount = 1)
        {
            _counts[static_cast<int>(resource)] += amount;
        }

        bool remove(Resource resource, int amount = 1)
        {
            int &count = _counts[static_cast<int>(resource)];
            if (count < amount)
                return false;
            count -= amount;
            return true;
        }

    private:
        std::array<int, Resources::COUNT> _counts{10, 0, 0, 0, 0, 0, 0};
};

class Player {
    public:
        int id() const { return _id; }
        void setId(int id) { _id = id; }
        int fd() const { return _fd; }
        void setFd(int fd) { _fd = fd; }
        int x() const { return _x; }
        int y() const { return _y; }
        void setPos(int x, int y) { _x = x; _y = y; }
        Orientation orientation() const { return _orientation; }
        void setOrientation(Orientation orientation) { _orientation = orientation; }
        int level() const { return _level; }
        void setLevel(int level) { _level = level; }
        void levelUp() { _level++; }
        const std::string &teamName() const { return _teamName; }
        void setTeamName(const std::string &name) { _teamName = name; }
        Inventory &inventory() { return _inventory; }
        const Inventory &inventory() const { return _inventory; }
        int foodTicks() const { return _foodTicks; }
        void decFoodTicks() { _foodTicks--; }
        void resetFoodTicks() { _foodTicks = 126; }
        bool frozen() const { return _frozen; }
        void setFrozen(bool frozen) { _frozen = frozen; }

        void turnRight()
        {
            _orientation = static_cast<Orientation>(_orientation % 4 + 1);
        }

        void turnLeft()
        {
            _orientation = static_cast<Orientation>((_orientation + 2) % 4 + 1);
        }

        void moveForward(Map &map)
        {
            switch (_orientation) {
                case NORTH: _y -= 1; break;
                case SOUTH: _y += 1; break;
                case EAST:  _x += 1; break;
                case WEST:  _x -= 1; break;
            }
            _x = map.wrap(_x, map.getWidth());
            _y = map.wrap(_y, map.getHeight());
        }

    private:
        int _id = 0;
        int _fd = -1;
        int _x = 0;
        int _y = 0;
        Orientation _orientation = NORTH;
        int _level = 1;
        std::string _teamName;
        Inventory _inventory;
        int _foodTicks = 126;
        bool _frozen = false;
};
