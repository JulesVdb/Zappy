/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1 [SSH: gonza-vps]
** File description:
** ArgsParse.hpp
*/

#pragma once

#include "Config.hpp"
#include <stdexcept>
#include <iostream>

class ArgsParser {
    public:
        static Config parse(int argc, char **argv);
        static bool verify(const Config &config);

    private:
        static void printHelp();
};
