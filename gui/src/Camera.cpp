/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Camera.cpp
*/

#include "Camera.hpp"
#include "Layout.hpp"
#include <array>
#include <string>

Camera::Camera(sf::RenderWindow &window)
{
    _view = window.getDefaultView();
    _uiView = window.getDefaultView();
}

void Camera::onKeyPressed(sf::Keyboard::Key key)
{
    _keys.insert(key);
}

void Camera::onKeyReleased(sf::Keyboard::Key key)
{
    _keys.erase(key);
}

void Camera::onFocusLost()
{
    _keys.clear();
}

void Camera::handleInput(float dt)
{
    sf::Vector2f move(0.f, 0.f);

    if (_keys.count(sf::Keyboard::Key::Z)) move.y -= SPEED * dt;
    if (_keys.count(sf::Keyboard::Key::S)) move.y += SPEED * dt;
    if (_keys.count(sf::Keyboard::Key::Q)) move.x -= SPEED * dt;
    if (_keys.count(sf::Keyboard::Key::D)) move.x += SPEED * dt;

    _view.move(move);

    if (_keys.count(sf::Keyboard::Key::Up))   _view.zoom(1.f - ZOOM_SPD * dt);
    if (_keys.count(sf::Keyboard::Key::Down))  _view.zoom(1.f + ZOOM_SPD * dt);
}

void Camera::onResize(sf::RenderWindow &window)
{
    const sf::Vector2f size(static_cast<float>(window.getSize().x),
                            static_cast<float>(window.getSize().y));
    const sf::Vector2f center = _view.getCenter();

    _uiView = sf::View(sf::FloatRect(sf::Vector2f(0.f, 0.f), size));
    _view.setSize(size);
    _view.setCenter(center);
}

void Camera::applyTo(sf::RenderWindow &window) const
{
    window.setView(_view);
}

void Camera::resetTo(sf::RenderWindow &window) const
{
    window.setView(_uiView);
}

void Camera::resetView(sf::RenderWindow &window)
{
    const sf::Vector2f size(static_cast<float>(window.getSize().x),
                            static_cast<float>(window.getSize().y));

    _view = sf::View(sf::FloatRect(sf::Vector2f(0.f, 0.f), size));
}

sf::Vector2f Camera::mapPixelToWorld(sf::RenderWindow &window, sf::Vector2i pixel) const
{
    return window.mapPixelToCoords(pixel, _view);
}

sf::FloatRect Camera::getResetButtonRect(sf::RenderWindow &window)
{
    const float winW = static_cast<float>(window.getSize().x);
    const float winH = static_cast<float>(window.getSize().y);
    const float panelW = Layout::sidePanelWidth(winW);
    const float x = Layout::panelX(winW) + 8.f;
    const float y = winH - BTN_H - 6.f;
    return sf::FloatRect(sf::Vector2f(x, y), sf::Vector2f(panelW - 16.f, BTN_H));
}

bool Camera::isResetButtonClicked(sf::RenderWindow &window, sf::Vector2i pos) const
{
    sf::FloatRect rect = getResetButtonRect(window);
    return rect.contains(sf::Vector2f(static_cast<float>(pos.x), static_cast<float>(pos.y)));
}

void Camera::drawResetButton(sf::RenderWindow &window, const sf::Font &font) const
{
    sf::FloatRect rect = getResetButtonRect(window);

    sf::RectangleShape btn(rect.size);
    btn.setFillColor(sf::Color(50, 50, 70, 220));
    btn.setOutlineColor(sf::Color(120, 120, 160));
    btn.setOutlineThickness(1.f);
    btn.setPosition(rect.position);
    window.draw(btn);

    sf::Text label(font, "Reset camera", 11);
    label.setFillColor(sf::Color::White);
    const sf::FloatRect lb = label.getLocalBounds();
    label.setPosition(sf::Vector2f(
        rect.position.x + (rect.size.x - lb.size.x) / 2.f,
        rect.position.y + (rect.size.y - lb.size.y) / 2.f - 2.f));
    window.draw(label);
}

void Camera::drawControls(sf::RenderWindow &window, const sf::Font &font) const
{
    static const std::array<std::string, 5> lines = {
        "Controles :",
        "Z/S/Q/D  ->  deplacer",
        "Haut     ->  zoom +",
        "Bas      ->  zoom -",
    };

    const float lineH = 18.f;
    const float padH = static_cast<float>(lines.size()) * lineH + 12.f;
    const float winW = static_cast<float>(window.getSize().x);
    const float winH = static_cast<float>(window.getSize().y);
    const float startX = Layout::panelX(winW) + 8.f;
    const float startY = winH - padH - BTN_H + 8.f;

    for (std::size_t i = 0; i < lines.size(); i++) {
        sf::Text text(font, lines[i], 12);
        text.setFillColor(sf::Color::White);
        text.setPosition(sf::Vector2f(startX, startY + i * lineH));
        window.draw(text);
    }
}
