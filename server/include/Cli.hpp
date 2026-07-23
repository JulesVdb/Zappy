/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Cli.hpp
*/

#pragma once

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include "Config.hpp"

class Cli {
    public:
        static void printBanner(const Config &config)
        {
            const char *R = "\033[0m";
            const char *B = "\033[1m";
            const char *G = "\033[32m";
            const char *C = "\033[36m";
            const char *Y = "\033[33m";

            std::cout << "\n"
                << C << B << "  ╔══════════════════════════════════════════╗\n"
                << "  ║" << R << "               " << B << Y << "ZAPPY SERVER" << R
                << "               " << C << B << "║\n"
                << "  ╠══════════════════════════════════════════╣\n" << R;

            auto row = [&](const char *label, const std::string &val) {
                std::cout << C << B << "  ║" << R
                          << "  " << std::left << std::setw(12) << label
                          << C << B << "│" << R
                          << "  " << Y << std::left << std::setw(24) << val << R << " "
                          << C << B << "║" << R << "\n";
            };
            auto rowCont = [&](const std::string &val) {
                std::cout << C << B << "  ║" << R
                          << "  " << std::setw(12) << ""
                          << C << B << "│" << R
                          << "  " << Y << std::left << std::setw(24) << val << R << " "
                          << C << B << "║" << R << "\n";
            };

            std::vector<std::string> teamLines;
            {
                std::string cur;
                for (size_t i = 0; i < config.teamNames().size(); i++) {
                    std::string part = (i ? ", " : "") + config.teamNames()[i];
                    if (!cur.empty() && cur.size() + part.size() > 24) {
                        teamLines.push_back(cur);
                        cur = config.teamNames()[i];
                    } else {
                        cur += part;
                    }
                }
                if (!cur.empty()) teamLines.push_back(cur);
            }

            row("Port",      std::to_string(config.port()));
            row("Map",       std::to_string(config.width()) + " x "
                + std::to_string(config.height()));
            row("Teams",     teamLines.empty() ? "" : teamLines[0]);
            for (size_t i = 1; i < teamLines.size(); i++)
                rowCont(teamLines[i]);
            row("Clients",   std::to_string(config.clientsNb()) + " / team");
            row("Frequency", std::to_string(config.freq()) + " Hz");
            row("Eggs",      std::to_string(config.clientsNb()
                * config.teamNames().size()) + " spawned");

            std::cout << C << B << "  ╚══════════════════════════════════════════╝\n" << R
                      << "\n  " << G << B << "● RUNNING" << R
                      << "  —  port " << Y << B << config.port() << R << "\n\n";
        }

        static void usage(const char *bin)
        {
            std::cout << "USAGE: " << bin
                      << " -p port -x width -y height"
                      << " -n name1 name2 ... -c clientsNb -f freq\n";
        }
};
