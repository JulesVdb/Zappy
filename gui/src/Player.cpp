/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Player.cpp
*/

#include <algorithm>
#include <vector>
#include <map>
#include <utility>
#include <string>
#include "Player.hpp"
#include "Layout.hpp"

PlayerRenderer::PlayerRenderer(const sf::Font &font)
    : _font(font),
      _colors{
          sf::Color(220, 80, 80),
          sf::Color(80, 120, 220),
          sf::Color(220, 180, 50),
          sf::Color(80, 200, 120),
          sf::Color(180, 80, 220),
          sf::Color(220, 130, 50),
      }
{
}

void PlayerRenderer::draw(sf::RenderWindow &window, const GameState &state) const
{
    if (state.width() == 0 || state.height() == 0)
        return;

    const float mapW = Layout::mapWidth(static_cast<float>(window.getSize().x));
    const float tileW = mapW / state.width();
    const float tileH = static_cast<float>(window.getSize().y) / state.height();
    const float radius = std::min(tileW, tileH) / 4.f;

    for (const auto &[id, player] : state.players()) {
        const float cx = player.x() * tileW + tileW / 2.f;
        const float cy = player.y() * tileH + tileH / 2.f;

        sf::Color color = sf::Color(200, 200, 200);
        for (std::size_t i = 0; i < state.teams().size(); i++) {
            if (state.teams()[i] == player.team()) {
                color = _colors[i % _colors.size()];
                break;
            }
        }

        sf::CircleShape circle(radius);
        circle.setFillColor(color);
        circle.setOutlineThickness(2.f);
        circle.setOutlineColor(sf::Color::White);
        circle.setOrigin(sf::Vector2f(radius, radius));
        circle.setPosition(sf::Vector2f(cx, cy));
        window.draw(circle);

        drawDirection(window, cx, cy, radius, player.orientation());
    }
}

void PlayerRenderer::drawDirection(sf::RenderWindow &window, float cx, float cy,
    float radius, int orientation) const
{
    float dx = 0.f;
    float dy = 0.f;

    switch (orientation) {
        case 1: dy = -1.f; break;
        case 2: dx = 1.f; break;
        case 3: dy = 1.f; break;
        case 4: dx = -1.f; break;
        default: return;
    }

    const float px = -dy;
    const float py = dx;
    const float hw = radius * 0.4f;
    const float base = radius + 3.f;
    const float tip = radius + 11.f;

    sf::ConvexShape tri;
    tri.setPointCount(3);
    tri.setPoint(0, sf::Vector2f(cx + dx * tip, cy + dy * tip));
    tri.setPoint(1, sf::Vector2f(cx + dx * base + px * hw, cy + dy * base + py * hw));
    tri.setPoint(2, sf::Vector2f(cx + dx * base - px * hw, cy + dy * base - py * hw));
    tri.setFillColor(sf::Color::White);
    tri.setOutlineColor(sf::Color::Black);
    tri.setOutlineThickness(1.f);
    window.draw(tri);
}

void PlayerRenderer::drawCountBadges(sf::RenderWindow &window, const GameState &state) const
{
    if (state.width() == 0 || state.height() == 0)
        return;

    const float mapW = Layout::mapWidth(static_cast<float>(window.getSize().x));
    const float tileW = mapW / state.width();
    const float tileH = static_cast<float>(window.getSize().y) / state.height();

    std::map<std::pair<int,int>, int> counts;
    for (const auto &[id, p] : state.players())
        counts[{p.x(), p.y()}]++;

    for (const auto &[pos, count] : counts) {
        if (count < 2) continue;

        const float tileX = pos.first * tileW;
        const float tileY = pos.second * tileH;

        const float bx = tileX + tileW - 14.f;
        const float by = tileY + 2.f;

        sf::RectangleShape badge(sf::Vector2f(12.f, 12.f));
        badge.setFillColor(sf::Color(220, 60, 60, 230));
        badge.setPosition(sf::Vector2f(bx, by));
        window.draw(badge);

        sf::Text text(_font, std::to_string(count), 9);
        text.setFillColor(sf::Color::White);
        const sf::FloatRect b = text.getLocalBounds();
        text.setOrigin(sf::Vector2f(b.size.x / 2.f, b.size.y / 2.f));
        text.setPosition(sf::Vector2f(bx + 6.f, by + 5.f));
        window.draw(text);
    }
}

void PlayerRenderer::drawLevels(sf::RenderWindow &window, const GameState &state) const
{
    if (state.width() == 0 || state.height() == 0)
        return;

    const float mapW = Layout::mapWidth(static_cast<float>(window.getSize().x));
    const float tileW = mapW / state.width();
    const float tileH = static_cast<float>(window.getSize().y) / state.height();

    for (const auto &[id, player] : state.players()) {
        const float cx = player.x() * tileW + tileW / 2.f;
        const float cy = player.y() * tileH + tileH / 2.f;

        sf::Text text(_font, std::to_string(player.level()), 12);
        text.setFillColor(sf::Color::White);
        text.setOutlineColor(sf::Color::Black);
        text.setOutlineThickness(1.f);
        const sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin(sf::Vector2f(bounds.size.x / 2.f, bounds.size.y / 2.f));
        text.setPosition(sf::Vector2f(cx, cy));
        window.draw(text);
    }
}
