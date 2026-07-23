/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** ExpulsionView.cpp
*/

#include "ExpulsionView.hpp"
#include "Layout.hpp"
#include <cstdint>

void ExpulsionView::update(GameState &state, float dt) const
{
    for (auto it = state.expulsions().begin(); it != state.expulsions().end();) {
        it->decTime(dt);
        if (it->timeLeft() <= 0.f)
            it = state.expulsions().erase(it);
        else
            ++it;
    }
}

void ExpulsionView::draw(sf::RenderWindow &window, const GameState &state) const
{
    if (state.width() == 0 || state.height() == 0)
        return;

    const float mapW = Layout::mapWidth(static_cast<float>(window.getSize().x));
    const float tileW = mapW / state.width();
    const float tileH = static_cast<float>(window.getSize().y) / state.height();
    const float maxR = std::min(tileW, tileH) * 2.4f;

    for (const Expulsion &e : state.expulsions()) {
        const float life = e.timeLeft() / DURATION;
        const float progress = 1.f - life;
        const float eased = progress * (2.f - progress);
        const float radius = maxR * (0.15f + 0.85f * eased);
        const float cx = e.x() * tileW + tileW / 2.f;
        const float cy = e.y() * tileH + tileH / 2.f;
        const auto alpha = static_cast<std::uint8_t>(life * 230.f);

        const float coreR = maxR * 0.5f * life;
        const auto coreA = static_cast<std::uint8_t>(life * life * 200.f);
        sf::CircleShape core(coreR, 24);
        core.setOrigin(sf::Vector2f(coreR, coreR));
        core.setPosition(sf::Vector2f(cx, cy));
        core.setFillColor(sf::Color(255, 200, 90, coreA));
        window.draw(core);

        sf::CircleShape wave(radius, 40);
        wave.setOrigin(sf::Vector2f(radius, radius));
        wave.setPosition(sf::Vector2f(cx, cy));
        wave.setFillColor(sf::Color::Transparent);
        wave.setOutlineThickness(5.f);
        wave.setOutlineColor(sf::Color(255, 140, 40, alpha));
        window.draw(wave);

        const float radius2 = radius * 0.65f;
        sf::CircleShape wave2(radius2, 40);
        wave2.setOrigin(sf::Vector2f(radius2, radius2));
        wave2.setPosition(sf::Vector2f(cx, cy));
        wave2.setFillColor(sf::Color::Transparent);
        wave2.setOutlineThickness(3.f);
        wave2.setOutlineColor(sf::Color(255, 90, 30, alpha));
        window.draw(wave2);
    }
}
