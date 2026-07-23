/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** SidePanel.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <array>
#include <string>
#include "GameState.hpp"
#include "Team.hpp"
#include "MapInfo.hpp"
#include "Legend.hpp"

class SidePanel {
public:
    explicit SidePanel(const sf::Font &font);

    void draw(sf::RenderWindow &window, const GameState &state,
        const Team &team, const MapInfo &mapInfo, const Legend &legend);

    bool handleClick(sf::Vector2i pos);

private:
    static constexpr float HEADER_H = 22.f;
    static constexpr float TOP = 70.f;

    class Section {
        public:
            Section(const std::string &title, bool expanded)
                : _title(title), _expanded(expanded) {}

            const std::string &title() const { return _title; }
            bool expanded() const { return _expanded; }
            void setExpanded(bool expanded) { _expanded = expanded; }
            const sf::FloatRect &header() const { return _header; }
            void setHeader(const sf::FloatRect &header) { _header = header; }

        private:
            std::string _title;
            bool _expanded;
            sf::FloatRect _header;
    };

    float drawHeader(sf::RenderWindow &window, Section &section,
        float x, float y, float width);

    const sf::Font &_font;
    std::array<Section, 3> _sections;
};
