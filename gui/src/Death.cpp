/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Death.cpp
*/

#include <algorithm>
#include <vector>
#include <cstdint>
#include "Death.hpp"
#include "Layout.hpp"

void Death::update(GameState &state, float dt) const
{
    std::vector<int> toRemove;

    for (auto &[id, dp] : state.dyingPlayers()) {
        dp.decTime(dt);
        if (dp.timeLeft() <= 0.f)
            toRemove.push_back(id);
    }
    for (int id : toRemove)
        state.dyingPlayers().erase(id);
}

void Death::draw(sf::RenderWindow &window, const GameState &state) const
{
    if (state.width() == 0 || state.height() == 0)
        return;

    const float mapW = Layout::mapWidth(static_cast<float>(window.getSize().x));
    const float tileW = mapW / state.width();
    const float tileH = static_cast<float>(window.getSize().y) / state.height();
    const float size = std::min(tileW, tileH) / 2.5f;

    for (const auto &[id, dp] : state.dyingPlayers()) {
        const float alpha = dp.timeLeft();
        const float cx = dp.player().x() * tileW + tileW / 2.f;
        const float cy = dp.player().y() * tileH + tileH / 2.f;
        const uint8_t a = static_cast<uint8_t>(alpha * 255);

        sf::RectangleShape h(sf::Vector2f(size, size / 5.f));
        h.setFillColor(sf::Color(220, 50, 50, a));
        h.setOrigin(sf::Vector2f(size / 2.f, size / 10.f));
        h.setPosition(sf::Vector2f(cx, cy));
        window.draw(h);

        sf::RectangleShape v(sf::Vector2f(size / 5.f, size));
        v.setFillColor(sf::Color(220, 50, 50, a));
        v.setOrigin(sf::Vector2f(size / 10.f, size / 2.f));
        v.setPosition(sf::Vector2f(cx, cy));
        window.draw(v);
    }
}
