/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** main.cpp
*/

#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include "Args.hpp"
#include "GameState.hpp"
#include "Parser.hpp"
#include "Network.hpp"
#include "Layout.hpp"
#include "Map.hpp"
#include "Player.hpp"
#include "Eggs.hpp"
#include "Team.hpp"
#include "Timer.hpp"
#include "Frequency.hpp"
#include "Camera.hpp"
#include "Legend.hpp"
#include "Death.hpp"
#include "TileInfo.hpp"
#include "MapInfo.hpp"
#include "Console.hpp"
#include "ConsoleCommandHandler.hpp"
#include "CommandValidator.hpp"
#include "MessagesView.hpp"
#include "IncantationView.hpp"
#include "ExpulsionView.hpp"
#include "SidePanel.hpp"
#include "Item.hpp"

static void handleTileClick(GameState &state, Camera &camera,
    sf::RenderWindow &window, sf::Vector2i pixel)
{
    const sf::Vector2f world = camera.mapPixelToWorld(window, pixel);
    const float mapW = Layout::mapWidth(static_cast<float>(window.getSize().x));
    const float tileW = mapW / state.width();
    const float tileH = static_cast<float>(window.getSize().y) / state.height();
    const int tx = static_cast<int>(world.x / tileW);
    const int ty = static_cast<int>(world.y / tileH);

    if (tx >= 0 && tx < state.width() && ty >= 0 && ty < state.height())
        state.selectedTile() = {tx, ty};
    else
        state.selectedTile() = std::nullopt;
}

static void drawVictory(sf::RenderWindow &window, const GameState &state,
    const sf::Font &font)
{
    sf::RectangleShape overlay(sf::Vector2f(window.getSize()));
    overlay.setFillColor(sf::Color(0, 0, 0, 190));
    window.draw(overlay);

    const float cx = window.getSize().x / 2.f;
    const float cy = window.getSize().y / 2.f;
    float bottom = cy;
    const sf::Texture *vic = ItemTextures::victory();

    if (vic) {
        const sf::Vector2u sz = vic->getSize();
        const float maxH = window.getSize().y * 0.45f;
        const float scale = (sz.y > maxH) ? maxH / sz.y : 1.f;
        sf::Sprite sprite(*vic);
        sprite.setScale({scale, scale});
        sprite.setOrigin({sz.x / 2.f, sz.y / 2.f});
        sprite.setPosition({cx, cy - 40.f});
        window.draw(sprite);
        bottom = cy - 40.f + (sz.y * scale) / 2.f;
    }

    sf::Text sub(font, state.winner() + "  wins!", 40);
    sub.setFillColor(sf::Color(135, 206, 250));
    sub.setStyle(sf::Text::Bold);
    const sf::FloatRect sb = sub.getLocalBounds();
    sub.setOrigin({sb.size.x / 2.f, sb.size.y / 2.f});
    sub.setPosition({cx, bottom + 40.f});
    window.draw(sub);
}

static void gameLoop(sf::RenderWindow &window, Network &net)
{
    GameState state;
    Parser parser;
    sf::Font font;
    sf::Clock clock;
    sf::Clock timerClock;
    Camera camera(window);
    (void)font.openFromFile(Layout::FONT_PATH);
    Map map;
    Eggs eggs;
    PlayerRenderer players(font);
    Death death;
    Timer timer(font);
    Team teams(font);
    MapInfo mapInfo(font);
    Frequency frequency(font);
    Legend legend(font);
    TileInfo tileInfo(font);
    Console console;
    ConsoleCommandHandler commandHandler;
    CommandValidator validator;
    MessagesView messages(font);
    IncantationView incantation;
    ExpulsionView expulsion;
    SidePanel panel(font);

    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
            if (event->is<sf::Event::FocusLost>())
                camera.onFocusLost();
            if (event->is<sf::Event::Resized>())
                camera.onResize(window);
            if (const auto *kp = event->getIf<sf::Event::KeyPressed>())
                camera.onKeyPressed(kp->code);
            if (const auto *kr = event->getIf<sf::Event::KeyReleased>())
                camera.onKeyReleased(kr->code);
            if (const auto *click = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (click->button == sf::Mouse::Button::Left) {
                    if (camera.isResetButtonClicked(window, click->position))
                        camera.resetView(window);
                    else if (panel.handleClick(click->position)) {
                    } else if (state.width() > 0 && state.height() > 0)
                        handleTileClick(state, camera, window, click->position);
                }
            }
        }
        camera.handleInput(dt);
        for (const auto &cmd : console.poll())
            commandHandler.handle(cmd, validator, state, net);
        net.poll(parser, state);

        death.update(state, dt);
        eggs.updateHatchings(state, dt);
        expulsion.update(state, dt);

        window.clear(sf::Color(20, 20, 20));

        camera.applyTo(window);
        map.draw(window, state);
        eggs.draw(window, state);
        eggs.drawHatchings(window, state);
        expulsion.draw(window, state);
        incantation.draw(window, state, timerClock.getElapsedTime().asSeconds());
        players.draw(window, state);
        death.draw(window, state);
        players.drawLevels(window, state);
        players.drawCountBadges(window, state);

        camera.resetTo(window);
        tileInfo.draw(window, state);
        panel.draw(window, state, teams, mapInfo, legend);
        timer.draw(window, timerClock.getElapsedTime().asSeconds());
        frequency.draw(window, state);
        messages.draw(window, state);
        camera.drawControls(window, font);
        camera.drawResetButton(window, font);

        if (!state.winner().empty())
            drawVictory(window, state, font);

        window.display();
    }
}

int main(int argc, char **argv)
{
    for (int i = 1; i < argc; i++) {
        if (std::string(argv[i]) == "-help") {
            Args::usage(argv[0]);
            return 0;
        }
    }

    auto args = Args::parse(argc, argv);
    if (!args)
        return 84;

    Network net;
    if (!net.connect(*args))
        return 84;
    if (!net.handshake())
        return 84;

    sf::RenderWindow window(sf::VideoMode({1280, 720}), "Zappy GUI");
    window.setFramerateLimit(60);
    gameLoop(window, net);

    return 0;
}
