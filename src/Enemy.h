//
// Created by gorny on 11.12.2026.
//

#ifndef CMAKESFMLPROJECT_ENEMY_H
#define CMAKESFMLPROJECT_ENEMY_H
#include "Character.h"
#include <random>

class Enemy : public Character
{
    sf::Clock m_clock;
    float dx = 0.f;
    float dy = 0.f;
    std::mt19937 m_gen;

public:
    Enemy(float size, sf::Vector2f startPosition, float velocity = 1.f, sf::Color color = sf::Color::Red);

    void move(const Board& board) override;

};


#endif //CMAKESFMLPROJECT_ENEMY_H
