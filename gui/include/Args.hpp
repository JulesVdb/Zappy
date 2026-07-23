/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Args.hpp
*/

#pragma once

#include <string>
#include <optional>

class Args {
    public:
        const std::string &host() const { return _host; }
        unsigned short port() const { return _port; }

        static std::optional<Args> parse(int argc, char **argv);
        static void usage(const char *bin);

    private:
        std::string _host = "localhost";
        unsigned short _port = 0;
};
