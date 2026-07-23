/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Timer.cpp
*/

#include "Timer.hpp"
#include "Layout.hpp"
#include <sstream>
#include <iomanip>

Timer::Timer(const sf::Font &font)
    : _font(font)
{
}

void Timer::draw(sf::RenderWindow &window, float elapsed) const
{
    int minutes = static_cast<int>(elapsed) / 60;
    int seconds = static_cast<int>(elapsed) % 60;

    std::ostringstream ss;
    ss << std::setfill('0') << std::setw(2) << minutes
       << ":" << std::setfill('0') << std::setw(2) << seconds;

    const float winW = static_cast<float>(window.getSize().x);
    const float panelX = Layout::panelX(winW);

    sf::Text timerText(_font, ss.str(), 22);
    timerText.setFillColor(sf::Color::White);
    timerText.setPosition(sf::Vector2f(panelX + 12.f, 12.f));
    window.draw(timerText);
}
