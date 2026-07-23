/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Map.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <array>
#include "GameState.hpp"
#include "Item.hpp"

class Map {
public:
    void draw(sf::RenderWindow &window, const GameState &state) const;
    static constexpr std::array<sf::Color, 7> COLORS = {{
        sf::Color(80,  200, 80),
        sf::Color(240, 220, 50),
        sf::Color(240, 140, 40),
        sf::Color(160, 80,  220),
        sf::Color(60,  210, 210),
        sf::Color(240, 100, 160),
        sf::Color(220, 220, 220),
    }};
    static constexpr std::array<const sf::Texture *(*)(), 7> GETTERS = {{
        ItemTextures::heal, ItemTextures::potion, ItemTextures::sword,
        ItemTextures::pickaxe, ItemTextures::pickaxeVampire,
        ItemTextures::botrk, ItemTextures::infinitySword
    }};
};
