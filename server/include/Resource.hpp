/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Resource.hpp
*/

#pragma once

#include <string>
#include <array>

enum class Resource {
    FOOD,
    LINEMATE,
    DERAUMERE,
    SIBUR,
    MENDIANE,
    PHIRAS,
    THYSTAME
};

class Resources {
    public:
        static constexpr int COUNT = 7;

        static const std::array<Resource, COUNT> &all();
        static const std::string &name(Resource resource);
        static bool fromString(const std::string &name, Resource &out);
        static int index(Resource resource);
        static double density(Resource resource);
};
