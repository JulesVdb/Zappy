/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** MapInfo.cpp
*/

#include "MapInfo.hpp"
#include <sstream>
#include <array>
#include <string>

MapInfo::MapInfo(const sf::Font &font)
    : _font(font)
{
}

float MapInfo::drawContent(sf::RenderWindow &window, const GameState &state,
    float x, float y, float width) const
{
    const float lineH = 16.f;
    const float startY = y;
    (void)width;

    std::array<std::string, 4> lines;
    {
        std::ostringstream ss;
        ss << "Taille : " << state.width() << "x" << state.height();
        lines[0] = ss.str();
    }
    {
        std::ostringstream ss;
        ss << "Joueurs : " << state.players().size();
        lines[1] = ss.str();
    }
    {
        std::ostringstream ss;
        ss << "Oeufs : " << state.eggs().size();
        lines[2] = ss.str();
    }
    {
        std::ostringstream ss;
        ss << "Equipes : " << state.teams().size();
        lines[3] = ss.str();
    }

    for (const auto &line : lines) {
        sf::Text text(_font, line, 11);
        text.setFillColor(sf::Color::White);
        text.setPosition(sf::Vector2f(x, y));
        window.draw(text);
        y += lineH;
    }
    return y - startY;
}
