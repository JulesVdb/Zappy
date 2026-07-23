/*
** EPITECH PROJECT, 2024
** Zappy Server
** File description:
** Entry point
*/

#include "ArgsParse.hpp"
#include "Server.hpp"
#include "Cli.hpp"
#include <cstdlib>
#include <ctime>
#include <string>

int main(int argc, char **argv)
{
    for (int i = 1; i < argc; i++) {
        if (std::string(argv[i]) == "-h") {
            Cli::usage(argv[0]);
            return 0;
        }
    }
    srand(static_cast<unsigned int>(time(nullptr)));
    Config config = ArgsParser::parse(argc, argv);
    if (!ArgsParser::verify(config)) {
        Cli::usage(argv[0]);
        return 84;
    }
    Cli::printBanner(config);
    Server server(config);
    server.run();
    return 0;
}
