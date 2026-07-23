/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Parser.hpp
*/

#pragma once

#include <string>
#include <sstream>
#include "GameState.hpp"

class Parser {
public:
    void feed(const std::string &data, GameState &state);

private:
    static constexpr std::size_t MAX_LOG = 50;

    std::string _buffer;

    static int parseId(const std::string &sid);

    void parseLine(const std::string &line, GameState &state);

    void parseMsz(std::istringstream &ss, GameState &state);
    void parseBct(std::istringstream &ss, GameState &state);
    void parseTna(std::istringstream &ss, GameState &state);
    void parsePnw(std::istringstream &ss, GameState &state);
    void parsePpo(std::istringstream &ss, GameState &state);
    void parsePlv(std::istringstream &ss, GameState &state);
    void parsePdi(std::istringstream &ss, GameState &state);
    void parseEnw(std::istringstream &ss, GameState &state);
    void parseEbo(std::istringstream &ss, GameState &state);
    void parseEht(std::istringstream &ss, GameState &state);
    void parseEdi(std::istringstream &ss, GameState &state);
    void parseSgt(std::istringstream &ss, GameState &state);
    void parseSst(std::istringstream &ss, GameState &state);
    void parseSeg(std::istringstream &ss, GameState &state);
    void parsePgt(std::istringstream &ss, GameState &state);
    void parsePdr(std::istringstream &ss, GameState &state);
    void parsePin(std::istringstream &ss, GameState &state);
    void parsePbc(std::istringstream &ss, GameState &state);
    void parsePic(std::istringstream &ss, GameState &state);
    void parsePie(std::istringstream &ss, GameState &state);
    void parsePex(std::istringstream &ss, GameState &state);
    void parsePfk(std::istringstream &ss, GameState &state);
    void parseSmg(std::istringstream &ss, GameState &state);
};
