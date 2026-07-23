/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Frequency.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include "GameState.hpp"

class Frequency {
public:
    explicit Frequency(const sf::Font &font);

    void draw(sf::RenderWindow &window, const GameState &state) const;

private:
    const sf::Font &_font;
};
