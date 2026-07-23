/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Map.cpp
*/

#include <algorithm>
#include <vector>
#include "Map.hpp"
#include "Layout.hpp"

static void drawResources(sf::RenderWindow &window, const Tile &tile,
    float tileX, float tileY, float tileW, float tileH)
{
    const float dotSize = std::min(tileW, tileH) / 4.f;
    int quantities[7];
    for (int i = 0; i < 7; i++)
        quantities[i] = tile.get(i);

    int col = 0, row = 0;
    for (int i = 0; i < 7; i++) {
        if (quantities[i] <= 0)
            continue;
        const float px = tileX + 3.f + col * (dotSize + 2.f);
        const float py = tileY + 3.f + row * (dotSize + 2.f);
        const sf::Texture *texture = Map::GETTERS[i]();

        if (texture) {
            sf::Sprite sprite(*texture);
            auto size = texture->getSize();
            sprite.setScale(sf::Vector2f(dotSize / size.x, dotSize / size.y));
            sprite.setPosition(sf::Vector2f(px, py));
            window.draw(sprite);
        } else {
            sf::RectangleShape dot(sf::Vector2f(dotSize, dotSize));
            dot.setFillColor(Map::COLORS[i]);
            dot.setPosition(sf::Vector2f(px, py));
            window.draw(dot);
        }
        col++;
        if (col >= 3) { col = 0; row++; }
    }
}

void Map::draw(sf::RenderWindow &window, const GameState &state) const
{
    if (state.width() == 0 || state.height() == 0)
        return;

    const float mapW = Layout::mapWidth(static_cast<float>(window.getSize().x));
    const float tileW = mapW / state.width();
    const float tileH = static_cast<float>(window.getSize().y) / state.height();

    for (int y = 0; y < state.height(); y++) {
        for (int x = 0; x < state.width(); x++) {
            const Tile &tile = state.map()[y][x];
            const float px = x * tileW + 1.f;
            const float py = y * tileH + 1.f;

            sf::RectangleShape rect(sf::Vector2f(tileW - 2.f, tileH - 2.f));
            rect.setPosition(sf::Vector2f(px, py));
            rect.setFillColor(sf::Color(45, 45, 60));
            window.draw(rect);

            drawResources(window, tile, px, py, tileW, tileH);
        }
    }
}
