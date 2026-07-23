/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Eggs.cpp
*/

#include <algorithm>
#include <cstdint>
#include "Eggs.hpp"
#include "Layout.hpp"
#include "Item.hpp"

void Eggs::draw(sf::RenderWindow &window, const GameState &state) const
{
    if (state.width() == 0 || state.height() == 0)
        return;

    const float mapW = Layout::mapWidth(static_cast<float>(window.getSize().x));
    const float tileW = mapW / state.width();
    const float tileH = static_cast<float>(window.getSize().y) / state.height();
    const float radius = std::min(tileW, tileH) / 5.f;
    const float size = std::min(tileW, tileH) / 2.f;
    const sf::Texture *tex = ItemTextures::egg();

    const float haloR = std::min(tileW, tileH) / 3.f;

    for (const auto &[id, egg] : state.eggs()) {
        const float cx = egg.x() * tileW + tileW / 2.f;
        const float cy = egg.y() * tileH + tileH / 2.f;

        if (egg.ready()) {
            sf::CircleShape halo(haloR);
            halo.setOrigin(sf::Vector2f(haloR, haloR));
            halo.setPosition(sf::Vector2f(cx, cy));
            halo.setFillColor(sf::Color(120, 240, 160, 90));
            window.draw(halo);
        }

        if (tex) {
            const sf::Vector2u sz = tex->getSize();
            const float scale = size / std::max(sz.x, sz.y);
            sf::Sprite sprite(*tex);
            sprite.setScale(sf::Vector2f(scale, scale));
            sprite.setOrigin(sf::Vector2f(sz.x / 2.f, sz.y / 2.f));
            sprite.setPosition(sf::Vector2f(cx, cy));
            window.draw(sprite);
        } else {
            sf::CircleShape shape(radius, 8);
            shape.setFillColor(sf::Color(240, 230, 180));
            shape.setOutlineThickness(1.5f);
            shape.setOutlineColor(sf::Color(180, 160, 80));
            shape.setOrigin(sf::Vector2f(radius, radius));
            shape.setPosition(sf::Vector2f(cx, cy));
            window.draw(shape);
        }
    }
}

void Eggs::updateHatchings(GameState &state, float dt) const
{
    for (auto it = state.hatchings().begin(); it != state.hatchings().end();) {
        it->decTime(dt);
        if (it->timeLeft() <= 0.f)
            it = state.hatchings().erase(it);
        else
            ++it;
    }
}

void Eggs::drawHatchings(sf::RenderWindow &window, const GameState &state) const
{
    if (state.width() == 0 || state.height() == 0)
        return;

    const float mapW = Layout::mapWidth(static_cast<float>(window.getSize().x));
    const float tileW = mapW / state.width();
    const float tileH = static_cast<float>(window.getSize().y) / state.height();
    const float maxR = std::min(tileW, tileH) / 2.f;

    for (const Hatching &hatch : state.hatchings()) {
        const float t = hatch.timeLeft();
        const float grow = 1.f - t;
        const float eased = grow * (2.f - grow);
        const float r = maxR * (0.3f + 0.7f * eased);
        const auto alpha = static_cast<std::uint8_t>(t * 220.f);
        const float cx = hatch.x() * tileW + tileW / 2.f;
        const float cy = hatch.y() * tileH + tileH / 2.f;

        sf::CircleShape c(r, 24);
        c.setOrigin(sf::Vector2f(r, r));
        c.setPosition(sf::Vector2f(cx, cy));
        c.setFillColor(sf::Color(120, 240, 160, static_cast<std::uint8_t>(alpha / 3)));
        c.setOutlineThickness(2.f);
        c.setOutlineColor(sf::Color(120, 240, 160, alpha));
        window.draw(c);
    }
}
