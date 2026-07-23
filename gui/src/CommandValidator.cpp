/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** CommandValidator.cpp
*/

#include "CommandValidator.hpp"
#include <sstream>
#include <vector>
#include <cctype>
#include <iostream>

bool CommandValidator::isUint(const std::string &s)
{
    if (s.empty())
        return false;
    for (char c : s)
        if (!std::isdigit(static_cast<unsigned char>(c)))
            return false;
    return true;
}

bool CommandValidator::isFrequency(const std::string &s)
{
    if (!isUint(s) || s.size() > 5)
        return false;
    const int value = std::stoi(s);
    return value >= 2 && value <= 10000;
}

bool CommandValidator::isId(const std::string &s)
{
    return s.size() >= 2 && s[0] == '#' && isUint(s.substr(1));
}

bool CommandValidator::isValid(const std::string &line) const
{
    std::istringstream ss(line);
    std::vector<std::string> tok;
    std::string t;

    while (ss >> t)
        tok.push_back(t);
    if (tok.empty())
        return false;

    const std::string &cmd = tok[0];
    const std::size_t args = tok.size() - 1;

    if (cmd == "sgt")
        return args == 0;
    if (cmd == "sst") {
        if (args == 1 && isFrequency(tok[1]))
            return true;
        std::cerr << "[GUI] sst: frequency must be an integer between 2 and 10000\n";
        return false;
    }
    if (cmd == "ppo" || cmd == "plv" || cmd == "pin")
        return args == 1 && isId(tok[1]);

    std::cerr << "[GUI] unknown command: '" << cmd << "'\n"
              << "      valid commands: sgt, sst T, "
              << "ppo #n, plv #n, pin #n\n";
    return false;
}
