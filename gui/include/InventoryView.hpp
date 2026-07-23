/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** InventoryView.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <array>

class InventoryView {
public:
    explicit InventoryView(const sf::Font &font);

    float draw(sf::RenderWindow &window, const std::array<int, 7> &inv,
               float x, float y, float maxWidth, bool skipZero) const;

    float height(const std::array<int, 7> &inv, float maxWidth, bool skipZero) const;

private:
    static constexpr float ICON = 14.f;
    static constexpr float CELLW = 46.f;
    static constexpr float ROWH = 18.f;

    int perRow(float maxWidth) const;
    int cells(const std::array<int, 7> &inv, bool skipZero) const;

    const sf::Font &_font;
};
