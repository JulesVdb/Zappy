/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** IncantationView.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include "GameState.hpp"


class IncantationView {
public:
    void draw(sf::RenderWindow &window, const GameState &state, float time) const;

private:
    static constexpr float PULSE_SPEED = 3.0f;

    void drawOne(sf::RenderWindow &window, float cx, float cy,
        float tile, float time) const;
};
