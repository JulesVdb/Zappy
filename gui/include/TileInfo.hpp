/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** TileInfo.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <array>
#include "GameState.hpp"
#include "Item.hpp"
#include "InventoryView.hpp"

static constexpr float PAD = 8.f;
static constexpr float W = 200.f;
static constexpr float LINE_H = 20.f;

class ResourceEntry {
    public:
        constexpr ResourceEntry(const char *name,
            const sf::Texture *(*getter)(), int index)
            : _name(name), _getter(getter), _index(index) {}

        const char *name() const { return _name; }
        const sf::Texture *texture() const { return _getter(); }
        int index() const { return _index; }

    private:
        const char *_name;
        const sf::Texture *(*_getter)();
        int _index;
};

class TileInfo {
public:
    explicit TileInfo(const sf::Font &font);

    void draw(sf::RenderWindow &window, const GameState &state) const;

private:
    static constexpr std::array<ResourceEntry, 7> RESOURCES = {{
        { "Nourriture", ItemTextures::heal,           0 },
        { "Linemate",   ItemTextures::potion,         1 },
        { "Deraumere",  ItemTextures::sword,          2 },
        { "Sibur",      ItemTextures::pickaxe,        3 },
        { "Mendiane",   ItemTextures::pickaxeVampire, 4 },
        { "Phiras",     ItemTextures::botrk,          5 },
        { "Thystame",   ItemTextures::infinitySword,  6 },
    }};

    const sf::Font &_font;
    InventoryView _inventory;
};
