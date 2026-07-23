/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Item.cpp
*/

#include <map>
#include <optional>
#include <string>
#include "Item.hpp"
#include "Layout.hpp"

const sf::Texture *ItemTextures::_cached(const char *path)
{
    static std::map<std::string, std::optional<sf::Texture>> cache;

    auto it = cache.find(path);
    if (it == cache.end()) {
        std::optional<sf::Texture> loaded;
        sf::Texture texture;
        if (texture.loadFromFile(path))
            loaded = std::move(texture);
        it = cache.emplace(path, std::move(loaded)).first;
    }
    return it->second.has_value() ? &it->second.value() : nullptr;
}

const sf::Texture *ItemTextures::heal() { return _cached(Layout::HEAL_PATH); }
const sf::Texture *ItemTextures::potion() { return _cached(Layout::POTION_PATH); }
const sf::Texture *ItemTextures::sword() { return _cached(Layout::SWORD_PATH); }
const sf::Texture *ItemTextures::pickaxe() { return _cached(Layout::PICKAXE_PATH); }
const sf::Texture *ItemTextures::pickaxeVampire() { return _cached(Layout::PICKAXE_VAMPIRE_PATH); }
const sf::Texture *ItemTextures::botrk() { return _cached(Layout::BOTRK_PATH); }
const sf::Texture *ItemTextures::infinitySword() { return _cached(Layout::INFINITY_SWORD_PATH); }
const sf::Texture *ItemTextures::victory() { return _cached(Layout::VICTORY_PATH); }
const sf::Texture *ItemTextures::egg() { return _cached(Layout::EGG_PATH); }
