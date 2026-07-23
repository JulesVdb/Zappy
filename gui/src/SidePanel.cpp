/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** SidePanel.cpp
*/

#include "SidePanel.hpp"
#include "Layout.hpp"

SidePanel::SidePanel(const sf::Font &font)
    : _font(font),
      _sections{{
          {"Teams",     true},
          {"Map",       true},
          {"Resources", true},
      }}
{
}

float SidePanel::drawHeader(sf::RenderWindow &window, Section &section,
    float x, float y, float width)
{
    section.setHeader(sf::FloatRect(sf::Vector2f(x, y),
        sf::Vector2f(width, HEADER_H)));

    sf::RectangleShape bar(sf::Vector2f(width, HEADER_H));
    bar.setPosition(sf::Vector2f(x, y));
    bar.setFillColor(sf::Color(40, 40, 60, 220));
    window.draw(bar);

    const std::string sign = section.expanded() ? "[-] " : "[+] ";
    sf::Text text(_font, sign + section.title(), 13);
    text.setFillColor(sf::Color(200, 200, 220));
    text.setPosition(sf::Vector2f(x + 8.f, y + 3.f));
    window.draw(text);

    return HEADER_H + 2.f;
}

void SidePanel::draw(sf::RenderWindow &window, const GameState &state,
    const Team &team, const MapInfo &mapInfo, const Legend &legend)
{
    const float winW = static_cast<float>(window.getSize().x);
    const float winH = static_cast<float>(window.getSize().y);
    const float panelW = Layout::sidePanelWidth(winW);
    const float panelX = Layout::panelX(winW);
    const float x = panelX + 10.f;
    const float w = panelW - 20.f;

    sf::RectangleShape bg(sf::Vector2f(panelW, winH));
    bg.setFillColor(sf::Color(15, 15, 25, 230));
    bg.setPosition(sf::Vector2f(panelX, 0.f));
    window.draw(bg);

    sf::RectangleShape sep(sf::Vector2f(1.f, winH));
    sep.setFillColor(sf::Color(80, 80, 100, 200));
    sep.setPosition(sf::Vector2f(panelX, 0.f));
    window.draw(sep);

    float y = TOP;

    y += drawHeader(window, _sections[0], panelX, y, panelW);
    if (_sections[0].expanded())
        y += team.drawContent(window, state, x, y, w) + 6.f;

    y += drawHeader(window, _sections[1], panelX, y, panelW);
    if (_sections[1].expanded())
        y += mapInfo.drawContent(window, state, x, y, w) + 6.f;

    y += drawHeader(window, _sections[2], panelX, y, panelW);
    if (_sections[2].expanded())
        y += legend.drawContent(window, state, x, y, w) + 6.f;
}

bool SidePanel::handleClick(sf::Vector2i pos)
{
    const sf::Vector2f p(static_cast<float>(pos.x), static_cast<float>(pos.y));

    for (Section &section : _sections) {
        if (section.header().contains(p)) {
            section.setExpanded(!section.expanded());
            return true;
        }
    }
    return false;
}
