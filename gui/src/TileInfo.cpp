/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** TileInfo.cpp
*/

#include "TileInfo.hpp"
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>

TileInfo::TileInfo(const sf::Font &font)
    : _font(font), _inventory(font)
{
}

void TileInfo::draw(sf::RenderWindow &window, const GameState &state) const
{
    if (!state.selectedTile())
        return;
    const auto [tx, ty] = *state.selectedTile();
    if (ty < 0 || ty >= static_cast<int>(state.map().size()))
        return;
    if (tx < 0 || tx >= static_cast<int>(state.map()[ty].size()))
        return;

    const Tile &tile = state.map()[ty][tx];
    const float invW = W - PAD * 2;

    std::vector<const Player *> here;
    for (const auto &[id, p] : state.players())
        if (p.x() == tx && p.y() == ty)
            here.push_back(&p);

    int resCount = 0;
    for (const auto &res : RESOURCES)
        if (tile.get(res.index()) > 0)
            resCount++;

    int eggCount = 0;
    for (const auto &[id, e] : state.eggs())
        if (e.x() == tx && e.y() == ty)
            eggCount++;

    float h = PAD * 2 + LINE_H * 1.5f + resCount * LINE_H
        + (eggCount > 0 ? LINE_H : 0.f);
    for (const Player *p : here)
        h += LINE_H + _inventory.height(p->inventory(), invW, true);

    sf::RectangleShape bg(sf::Vector2f(W, h));
    bg.setFillColor(sf::Color(30, 30, 30, 210));
    bg.setOutlineColor(sf::Color(100, 100, 100));
    bg.setOutlineThickness(1.f);
    bg.setPosition(sf::Vector2f(PAD, PAD));
    window.draw(bg);

    float y = PAD * 2;

    std::ostringstream title;
    title << "Case (" << tx << ", " << ty << ")";
    sf::Text titleText(_font, title.str(), 13);
    titleText.setFillColor(sf::Color::White);
    titleText.setStyle(sf::Text::Bold);
    titleText.setPosition(sf::Vector2f(PAD * 2, y));
    window.draw(titleText);
    y += LINE_H;

    sf::RectangleShape sep(sf::Vector2f(W - PAD * 2, 1.f));
    sep.setFillColor(sf::Color(100, 100, 100));
    sep.setPosition(sf::Vector2f(PAD * 2, y));
    window.draw(sep);
    y += LINE_H * 0.5f;

    for (const auto &res : RESOURCES) {
        int count = tile.get(res.index());
        if (count == 0)
            continue;

        const sf::Texture *tex = res.texture();
        if (tex) {
            sf::Sprite icon(*tex);
            const sf::Vector2u sz = tex->getSize();
            const float scale = 14.f / std::max(sz.x, sz.y);
            icon.setScale(sf::Vector2f(scale, scale));
            icon.setPosition(sf::Vector2f(PAD * 2, y + 2.f));
            window.draw(icon);
        }

        std::ostringstream line;
        line << res.name() << ": " << count;
        sf::Text text(_font, line.str(), 12);
        text.setFillColor(count > 0 ? sf::Color::White : sf::Color(120, 120, 120));
        text.setPosition(sf::Vector2f(PAD * 2 + 18.f, y));
        window.draw(text);
        y += LINE_H;
    }

    if (eggCount > 0) {
        sf::Text eggText(_font, "Oeufs: " + std::to_string(eggCount), 12);
        eggText.setFillColor(sf::Color(240, 230, 180));
        eggText.setPosition(sf::Vector2f(PAD * 2, y));
        window.draw(eggText);
        y += LINE_H;
    }

    for (const Player *p : here) {
        std::ostringstream head;
        head << "#" << p->id() << "  " << p->team() << "  lvl " << p->level();
        sf::Text pText(_font, head.str(), 12);
        pText.setFillColor(sf::Color(180, 220, 255));
        pText.setPosition(sf::Vector2f(PAD * 2, y));
        window.draw(pText);
        y += LINE_H;
        y += _inventory.draw(window, p->inventory(), PAD * 2, y, invW, true);
    }
}
