/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Frequency.cpp
*/

#include "Frequency.hpp"
#include "Layout.hpp"
#include <sstream>

Frequency::Frequency(const sf::Font &font)
    : _font(font)
{
}

void Frequency::draw(sf::RenderWindow &window, const GameState &state) const
{
    const float winW = static_cast<float>(window.getSize().x);
    const float panelX = Layout::panelX(winW);

    std::ostringstream ss;
    ss << "f: " << state.timeUnit();

    sf::Text text(_font, ss.str(), 18);
    text.setFillColor(sf::Color(180, 180, 200));
    text.setPosition(sf::Vector2f(panelX + 12.f, 42.f));
    window.draw(text);
}
