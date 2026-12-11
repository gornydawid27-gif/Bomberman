//
// Created by gorny on 11.12.2026.
//

#include "Enemy.h"

Enemy::Enemy(float size, sf::Vector2f startPosition)
    : Character{size, startPosition, 3.f, sf::Color::Red}
{
}

void Enemy::move(const Board&)
{
}
