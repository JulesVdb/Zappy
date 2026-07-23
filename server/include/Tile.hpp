/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1 [SSH: gonza-vps]
** File description:
** Tile.hpp
*/

#pragma once

#include <array>
#include "Resource.hpp"

class Tile {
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
        std::array<int, Resources::COUNT> _counts{};
};
