/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** CommandValidator.hpp
*/

#pragma once

#include <string>

class CommandValidator {
public:
    bool isValid(const std::string &line) const;

private:
    static bool isUint(const std::string &s);
    static bool isFrequency(const std::string &s);
    static bool isId(const std::string &s);
};
