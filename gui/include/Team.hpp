/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Team.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "GameState.hpp"
#include "InventoryView.hpp"

class Team {
public:
    explicit Team(const sf::Font &font);

    float drawContent(sf::RenderWindow &window, const GameState &state,
        float x, float y, float width) const;

private:
    int  getMaxLevel(const GameState &state, const std::string &teamName) const;
    void drawPlayers(sf::RenderWindow &window, const GameState &state,
        const std::string &teamName, sf::Color color,
        float x, float &y) const;
    std::array<int, 7> teamInventory(const GameState &state,
        const std::string &teamName) const;

    const sf::Font &_font;
    std::vector<sf::Color> _colors;
    InventoryView _inventory;
};
