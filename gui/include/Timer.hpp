/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Timer.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>

class Timer {
public:
    explicit Timer(const sf::Font &font);

    void draw(sf::RenderWindow &window, float elapsed) const;

private:
    const sf::Font &_font;
};
