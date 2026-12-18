//
// Created by gorny on 04.12.2026.
//

#ifndef CMAKESFMLPROJECT_PLAYER_H
#define CMAKESFMLPROJECT_PLAYER_H
#include "Character.h"


class Player : public Character
{
public:
    Player(float size);

    void move(const Board& board) override;
    void reset();
};


#endif //CMAKESFMLPROJECT_PLAYER_H
