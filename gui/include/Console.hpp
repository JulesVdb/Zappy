/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Console.hpp
*/

#pragma once

#include <string>
#include <vector>

class Console {
public:
    std::vector<std::string> poll();

private:
    std::string _buffer;
};
