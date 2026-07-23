/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Legend.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <array>
#include "GameState.hpp"
#include "Item.hpp"

class Legend {
public:
    explicit Legend(const sf::Font &font);

    float drawContent(sf::RenderWindow &window, const GameState &state,
        float x, float y, float width) const;

private:
    static constexpr std::array<const char *, 7> NAMES = {{
        "food", "linemate", "deraumere", "sibur",
        "mendiane", "phiras", "thystame"
    }};
    static constexpr std::array<const sf::Texture *(*)(), 7> GETTERS = {{
        ItemTextures::heal, ItemTextures::potion, ItemTextures::sword,
        ItemTextures::pickaxe, ItemTextures::pickaxeVampire,
        ItemTextures::botrk, ItemTextures::infinitySword
    }};
    static constexpr std::array<sf::Color, 7> FALLBACKS = {{
        sf::Color(80,  200, 80),  sf::Color(240, 220, 50),
        sf::Color(240, 140, 40),  sf::Color(160, 80,  220),
        sf::Color(60,  210, 210), sf::Color(240, 100, 160),
        sf::Color(220, 220, 220),
    }};

    const sf::Font &_font;
};
