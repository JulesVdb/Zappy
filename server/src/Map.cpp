/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1 [SSH: gonza-vps]
** File description:
** Map.cpp
*/

#include <cmath>
#include "Map.hpp"

Map::Map(int width, int height) : _width(width), _height(height)
{
    _tiles.resize(height, std::vector<Tile>(width));
    spawnResources();
}

void Map::placeResource(int amount, Resource resource)
{
    for (int i = 0; i < amount; i++) {
        int x = rand() % _width;
        int y = rand() % _height;
        _tiles[y][x].add(resource);
    }
}

void Map::spawnResources()
{
    int area = _width * _height;
    for (Resource resource : Resources::all()) {
        int amount = std::max(1, (int)std::round(area * Resources::density(resource)));
        placeResource(amount, resource);
    }
}

int Map::countResource(Resource resource) const
{
    int count = 0;
    for (const auto &row : _tiles)
        for (const auto &tile : row)
            count += tile.get(resource);
    return count;
}

void Map::respawnResources()
{
    int area = _width * _height;

    for (Resource resource : Resources::all()) {
        int target = std::max(1, (int)std::round(area * Resources::density(resource)));
        int diff = target - countResource(resource);
        if (diff > 0)
            placeResource(diff, resource);
    }
}

int Map::wrap(int val, int max) const
{
    return ((val % max) + max) % max;
}

Tile &Map::getTile(int x, int y)
{
    return _tiles[wrap(y, _height)][wrap(x, _width)];
}
