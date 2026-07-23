/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** InventoryView.cpp
*/

#include "InventoryView.hpp"
#include "Item.hpp"
#include <string>
#include <algorithm>

InventoryView::InventoryView(const sf::Font &font)
    : _font(font)
{
}

int InventoryView::perRow(float maxWidth) const
{
    return std::max(1, static_cast<int>(maxWidth / CELLW));
}

int InventoryView::cells(const std::array<int, 7> &inv, bool skipZero) const
{
    int n = 0;
    for (int i = 0; i < 7; i++)
        if (!(skipZero && inv[i] == 0))
            n++;
    return n;
}

float InventoryView::height(const std::array<int, 7> &inv, float maxWidth,
    bool skipZero) const
{
    const int n = cells(inv, skipZero);
    if (n == 0)
        return 0.f;
    const int rows = (n + perRow(maxWidth) - 1) / perRow(maxWidth);
    return rows * ROWH;
}

float InventoryView::draw(sf::RenderWindow &window, const std::array<int, 7> &inv,
    float x, float y, float maxWidth, bool skipZero) const
{
    static const std::array<const sf::Texture *(*)(), 7> getters = {
        ItemTextures::heal, ItemTextures::potion, ItemTextures::sword,
        ItemTextures::pickaxe, ItemTextures::pickaxeVampire,
        ItemTextures::botrk, ItemTextures::infinitySword
    };
    static const std::array<sf::Color, 7> fallbacks = {
        sf::Color(80, 200, 80),  sf::Color(240, 220, 50), sf::Color(240, 140, 40),
        sf::Color(160, 80, 220), sf::Color(60, 210, 210), sf::Color(240, 100, 160),
        sf::Color(220, 220, 220),
    };
    const int columns = perRow(maxWidth);
    int slot = 0;

    for (int i = 0; i < 7; i++) {
        if (skipZero && inv[i] == 0)
            continue;
        const float cx = x + (slot % columns) * CELLW;
        const float cy = y + (slot / columns) * ROWH;
        const sf::Texture *tex = getters[i]();

        if (tex) {
            sf::Sprite sprite(*tex);
            const auto sz = tex->getSize();
            sprite.setScale(sf::Vector2f(ICON / sz.x, ICON / sz.y));
            sprite.setPosition(sf::Vector2f(cx, cy));
            window.draw(sprite);
        } else {
            sf::RectangleShape dot(sf::Vector2f(ICON, ICON));
            dot.setFillColor(fallbacks[i]);
            dot.setPosition(sf::Vector2f(cx, cy));
            window.draw(dot);
        }
        sf::Text label(_font, "x" + std::to_string(inv[i]), 11);
        label.setFillColor(sf::Color::White);
        label.setPosition(sf::Vector2f(cx + ICON + 2.f, cy));
        window.draw(label);
        slot++;
    }
    return height(inv, maxWidth, skipZero);
}
