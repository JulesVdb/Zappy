/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Args.cpp
*/

#include <iostream>
#include <string>
#include "Args.hpp"

void Args::usage(const char *bin)
{
    std::cout << "USAGE: " << bin << " -p port -h machine\n"
              << "\tport\t\tport number of the server\n"
              << "\tmachine\t\thostname of the server\n";
}

std::optional<Args> Args::parse(int argc, char **argv)
{
    Args args;

    for (int i = 1; i < argc; i++) {
        if (std::string(argv[i]) == "-p" && i + 1 < argc)
            args._port = static_cast<unsigned short>(std::stoi(argv[++i]));
        else if (std::string(argv[i]) == "-h" && i + 1 < argc)
            args._host = argv[++i];
    }
    if (args._port == 0) {
        usage(argv[0]);
        return std::nullopt;
    }
    return args;
}
