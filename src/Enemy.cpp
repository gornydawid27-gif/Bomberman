//
// Created by gorny on 11.12.2026.
//

#include "Enemy.h"

Enemy::Enemy(float size, sf::Vector2f startPosition, float velocity, sf::Color color)
    : Character{size, startPosition, velocity, color},
    m_gen{std::random_device{}()}
{
}

void Enemy::move(const Board& board)
{
    std::uniform_int_distribution dist{0,3};
    int direction = dist(m_gen);

    if (m_clock.getElapsedTime().asSeconds() >= 1.f || !m_if_success)
    {
        switch (direction)
        {
            //Ruch w lewo
        case 0:
            if (dx >= 0)
            {
                dx = -m_velocity;
                dy = 0.0;
            }
            break;
            //Ruch w prawo
        case 1:
            if (dx <= 0)
            {
                dx = m_velocity;
                dy = 0.0;
            }
            break;
            //Ruch w góre
        case 2:
            if (dy >= 0)
            {
                dy = -m_velocity;
                dx = 0.0;
            }
            break;
            //Ruch w dół
        case 3:
            if (dy <= 0)
            {
                dy = m_velocity;
                dx = 0.0;
            }
            break;
        }
        m_clock.restart();
    }

    tryMove(dx, dy, board);

}
