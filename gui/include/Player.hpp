/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Player.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include "GameState.hpp"

class PlayerRenderer {
public:
    explicit PlayerRenderer(const sf::Font &font);

    void draw(sf::RenderWindow &window, const GameState &state) const;
    void drawCountBadges(sf::RenderWindow &window, const GameState &state) const;
    void drawLevels(sf::RenderWindow &window, const GameState &state) const;

private:
    void drawDirection(sf::RenderWindow &window, float cx, float cy,
        float radius, int orientation) const;

    const sf::Font &_font;
    std::vector<sf::Color> _colors;
};
