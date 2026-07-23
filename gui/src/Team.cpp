/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Team.cpp
*/

#include "Team.hpp"
#include "Layout.hpp"
#include <sstream>

Team::Team(const sf::Font &font)
    : _font(font),
      _colors{
          sf::Color(220, 80, 80),   sf::Color(80, 120, 220),
          sf::Color(220, 180, 50),  sf::Color(80, 200, 120),
          sf::Color(180, 80, 220),  sf::Color(220, 130, 50),
      },
      _inventory(font)
{
}

std::array<int, 7> Team::teamInventory(const GameState &state,
    const std::string &teamName) const
{
    std::array<int, 7> total = {};
    for (const auto &[id, p] : state.players())
        if (p.team() == teamName)
            for (int i = 0; i < 7; i++)
                total[i] += p.inventory()[i];
    return total;
}

int Team::getMaxLevel(const GameState &state, const std::string &teamName) const
{
    int maxLvl = 0;
    for (const auto &[id, p] : state.players())
        if (p.team() == teamName && p.level() > maxLvl)
            maxLvl = p.level();
    return maxLvl;
}

void Team::drawPlayers(sf::RenderWindow &window, const GameState &state,
    const std::string &teamName, sf::Color color, float x, float &y) const
{
    for (const auto &[id, p] : state.players()) {
        if (p.team() != teamName)
            continue;
        std::ostringstream ss;
        ss << "  #" << id << " (" << p.team() << ")  lvl " << p.level();
        sf::Text text(_font, ss.str(), 11);
        text.setFillColor(color);
        text.setPosition(sf::Vector2f(x + 6.f, y));
        window.draw(text);
        y += 18.f;
    }
}

float Team::drawContent(sf::RenderWindow &window, const GameState &state,
    float x, float y, float width) const
{
    const float boxSize = 14.f;
    const float teamRowH = 26.f;
    const float startY = y;

    for (std::size_t i = 0; i < state.teams().size(); i++) {
        const std::string &teamName = state.teams()[i];
        sf::Color color = _colors[i % _colors.size()];

        sf::RectangleShape box(sf::Vector2f(boxSize, boxSize));
        box.setFillColor(color);
        box.setPosition(sf::Vector2f(x, y + (teamRowH - boxSize) / 2.f));
        window.draw(box);

        std::ostringstream label;
        label << teamName << "  " << getMaxLevel(state, teamName) << "/8";

        sf::Text teamText(_font, label.str(), 13);
        teamText.setFillColor(sf::Color::White);
        teamText.setPosition(sf::Vector2f(x + boxSize + 6.f,
            y + (teamRowH - 13.f) / 2.f));
        window.draw(teamText);

        y += teamRowH;
        drawPlayers(window, state, teamName, color, x, y);
        y += _inventory.draw(window, teamInventory(state, teamName),
            x + 2.f, y, width, true) + 4.f;
    }
    return y - startY;
}
