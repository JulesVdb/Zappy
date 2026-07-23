/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Item.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>

class ItemTextures {
    public:
        static const sf::Texture *heal();
        static const sf::Texture *potion();
        static const sf::Texture *sword();
        static const sf::Texture *pickaxe();
        static const sf::Texture *pickaxeVampire();
        static const sf::Texture *botrk();
        static const sf::Texture *infinitySword();
        static const sf::Texture *victory();
        static const sf::Texture *egg();

    private:
        static const sf::Texture *_cached(const char *path);
};
