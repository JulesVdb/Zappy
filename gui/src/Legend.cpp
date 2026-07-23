/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Legend.cpp
*/

#include "Legend.hpp"
#include <sstream>

Legend::Legend(const sf::Font &font)
    : _font(font)
{
}

float Legend::drawContent(sf::RenderWindow &window, const GameState &state,
    float x, float y, float width) const
{
    const float iconSize = 14.f;
    const float rowH = 18.f;
    (void)width;

    for (std::size_t i = 0; i < 7; i++) {
        const float py = y + i * rowH;
        const sf::Texture *tex = GETTERS[i]();

        if (tex) {
            sf::Sprite sprite(*tex);
            auto size = tex->getSize();
            sprite.setScale(sf::Vector2f(iconSize / size.x, iconSize / size.y));
            sprite.setPosition(sf::Vector2f(x, py));
            window.draw(sprite);
        } else {
            sf::RectangleShape dot(sf::Vector2f(iconSize, iconSize));
            dot.setFillColor(FALLBACKS[i]);
            dot.setPosition(sf::Vector2f(x, py));
            window.draw(dot);
        }

        int total = 0;
        for (const auto &row : state.map())
            for (const auto &tile : row)
                total += tile.get(i);

        std::ostringstream label;
        label << NAMES[i] << " x" << total;
        sf::Text labelText(_font, label.str(), 11);
        labelText.setFillColor(sf::Color::White);
        labelText.setPosition(sf::Vector2f(x + iconSize + 6.f, py + 1.f));
        window.draw(labelText);
    }
    return 7 * rowH;
}
