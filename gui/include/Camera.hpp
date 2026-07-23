/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Camera.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <set>

class Camera {
public:
    Camera(sf::RenderWindow &window);

    void onKeyPressed(sf::Keyboard::Key key);
    void onKeyReleased(sf::Keyboard::Key key);
    void onFocusLost();
    void handleInput(float dt);
    void onResize(sf::RenderWindow &window);
    void applyTo(sf::RenderWindow &window) const;
    void resetTo(sf::RenderWindow &window) const;
    void resetView(sf::RenderWindow &window);
    void drawControls(sf::RenderWindow &window, const sf::Font &font) const;
    void drawResetButton(sf::RenderWindow &window, const sf::Font &font) const;
    bool isResetButtonClicked(sf::RenderWindow &window, sf::Vector2i pos) const;
    sf::Vector2f mapPixelToWorld(sf::RenderWindow &window, sf::Vector2i pixel) const;

private:
    static sf::FloatRect getResetButtonRect(sf::RenderWindow &window);

    sf::View _view;
    sf::View _uiView;
    std::set<sf::Keyboard::Key> _keys;

    static constexpr float BTN_H = 24.f;
    static constexpr float SPEED = 300.f;
    static constexpr float ZOOM_SPD = 1.5f;
};
