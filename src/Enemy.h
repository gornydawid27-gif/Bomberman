//
// Created by gorny on 11.12.2026.
//

#ifndef CMAKESFMLPROJECT_ENEMY_H
#define CMAKESFMLPROJECT_ENEMY_H
#include "Character.h"


class Enemy : public Character
{
public:
    Enemy(float size, sf::Vector2f startPosition);

    void move(const Board& board) override;
};


#endif //CMAKESFMLPROJECT_ENEMY_H
