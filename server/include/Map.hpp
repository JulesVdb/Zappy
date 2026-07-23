/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1 [SSH: gonza-vps]
** File description:
** Map.hpp
*/

#pragma once

#include <vector>
#include <cstdlib>
#include "Tile.hpp"
#include "Resource.hpp"

class Map {
    public:
        Map(int width, int height);
        void spawnResources();
        void respawnResources();
        int countResource(Resource resource) const;
        Tile &getTile(int x, int y);
        int wrap(int val, int max) const;
        int getWidth() const { return _width; }
        int getHeight() const { return _height; }

    private:
        int _width;
        int _height;
        std::vector<std::vector<Tile>> _tiles;
        void placeResource(int amount, Resource resource);
};
