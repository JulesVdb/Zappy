/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Eggs.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include "GameState.hpp"

class Eggs {
public:
    void draw(sf::RenderWindow &window, const GameState &state) const;
    void updateHatchings(GameState &state, float dt) const;
    void drawHatchings(sf::RenderWindow &window, const GameState &state) const;
};
