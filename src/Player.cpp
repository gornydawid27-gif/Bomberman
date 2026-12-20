//
// Created by gorny on 04.12.2026.
//

#include "Player.h"
#include <SFML/Window/Keyboard.hpp>

Player::Player(float size)
    : Character{size, {120.f, 360.f}, 5.f, sf::Color::Yellow}
{
}

void Player::move(const Board& board)
{
    // Zbieramy kierunek z klawiatury, zanim zmienimy pozycję.
    float dx = 0.f;
    float dy = 0.f;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
        dx -= m_velocity;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
        dx += m_velocity;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
        dy -= m_velocity;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
        dy += m_velocity;

    tryMove(dx, dy, board);
}

void Player::reset()
{
    setPosition({120.f, 360.f});
}
