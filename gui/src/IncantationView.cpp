/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** IncantationView.cpp
*/

#include "IncantationView.hpp"
#include "Layout.hpp"
#include <cmath>
#include <algorithm>

void IncantationView::drawOne(sf::RenderWindow &window, float cx, float cy,
    float tile, float time) const
{
    const sf::Color color(80, 160, 255);
    const float base = tile * 0.42f;
    const float pulse = 0.85f + 0.15f * std::sin(time * PULSE_SPEED);
    const float radius = base * pulse;

    sf::CircleShape glow(radius, 40);
    glow.setOrigin(sf::Vector2f(radius, radius));
    glow.setPosition(sf::Vector2f(cx, cy));
    glow.setFillColor(sf::Color(color.r, color.g, color.b, 60));
    window.draw(glow);


    sf::CircleShape ring(radius, 40);
    ring.setOrigin(sf::Vector2f(radius, radius));
    ring.setPosition(sf::Vector2f(cx, cy));
    ring.setFillColor(sf::Color::Transparent);
    ring.setOutlineThickness(2.f);
    ring.setOutlineColor(sf::Color(color.r, color.g, color.b, 220));
    window.draw(ring);
}

void IncantationView::draw(sf::RenderWindow &window, const GameState &state,
    float time) const
{
    if (state.width() == 0 || state.height() == 0)
        return;

    const float mapW = Layout::mapWidth(static_cast<float>(window.getSize().x));
    const float tileW = mapW / state.width();
    const float tileH = static_cast<float>(window.getSize().y) / state.height();
    const float tile = std::min(tileW, tileH);

    for (const Incantation &inc : state.incantations()) {
        if (inc.x() < 0 || inc.x() >= state.width() || inc.y() < 0 || inc.y() >= state.height())
            continue;
        const float cx = inc.x() * tileW + tileW / 2.f;
        const float cy = inc.y() * tileH + tileH / 2.f;
        drawOne(window, cx, cy, tile, time);
    }
}
