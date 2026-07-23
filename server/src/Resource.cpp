/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Resource.cpp
*/

#include "Resource.hpp"

static const std::array<Resource, Resources::COUNT> ALL = {
    Resource::FOOD, Resource::LINEMATE, Resource::DERAUMERE, Resource::SIBUR,
    Resource::MENDIANE, Resource::PHIRAS, Resource::THYSTAME
};

static const std::string NAMES[Resources::COUNT] = {
    "food", "linemate", "deraumere", "sibur", "mendiane", "phiras", "thystame"
};

static const double DENSITIES[Resources::COUNT] = {
    0.5, 0.3, 0.15, 0.1, 0.1, 0.08, 0.05
};

const std::array<Resource, Resources::COUNT> &Resources::all()
{
    return ALL;
}

const std::string &Resources::name(Resource resource)
{
    return NAMES[static_cast<int>(resource)];
}

int Resources::index(Resource resource)
{
    return static_cast<int>(resource);
}

double Resources::density(Resource resource)
{
    return DENSITIES[static_cast<int>(resource)];
}

bool Resources::fromString(const std::string &name, Resource &out)
{
    for (int i = 0; i < COUNT; i++) {
        if (name == NAMES[i]) {
            out = static_cast<Resource>(i);
            return true;
        }
    }
    return false;
}
