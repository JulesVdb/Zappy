/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** MessagesView.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include "GameState.hpp"


class MessagesView {
public:
    explicit MessagesView(const sf::Font &font);

    void draw(sf::RenderWindow &window, const GameState &state) const;

private:
    static constexpr std::size_t MAX_LINES = 6;

    const sf::Font &_font;
};
