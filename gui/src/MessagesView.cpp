/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** MessagesView.cpp
*/

#include "MessagesView.hpp"
#include <vector>
#include <string>
#include <utility>

MessagesView::MessagesView(const sf::Font &font)
    : _font(font)
{
}

void MessagesView::draw(sf::RenderWindow &window, const GameState &state) const
{
    std::vector<std::pair<std::string, sf::Color>> lines;

    for (const auto &m : state.serverMessages())
        lines.push_back({"[server] " + m, sf::Color(150, 200, 255)});
    for (const auto &b : state.broadcasts())
        lines.push_back({"#" + std::to_string(b.playerId()) + ": " + b.text(),
                         sf::Color(220, 220, 160)});
    if (lines.empty())
        return;

    const std::size_t start = lines.size() > MAX_LINES ? lines.size() - MAX_LINES : 0;
    const float lineH = 16.f;
    const float pad = 6.f;
    const float boxW = 320.f;
    const float boxH = (lines.size() - start) * lineH + pad * 2.f;
    const float x = 8.f;
    const float y = static_cast<float>(window.getSize().y) - boxH - 8.f;

    sf::RectangleShape bg(sf::Vector2f(boxW, boxH));
    bg.setFillColor(sf::Color(0, 0, 0, 150));
    bg.setPosition(sf::Vector2f(x, y));
    window.draw(bg);

    float ty = y + pad;
    for (std::size_t i = start; i < lines.size(); i++) {
        sf::Text text(_font, lines[i].first, 12);
        text.setFillColor(lines[i].second);
        text.setPosition(sf::Vector2f(x + pad, ty));
        window.draw(text);
        ty += lineH;
    }
}
