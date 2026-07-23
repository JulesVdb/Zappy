/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Death.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include "GameState.hpp"

class Death {
public:
    void update(GameState &state, float dt) const;
    void draw(sf::RenderWindow &window, const GameState &state) const;
};
