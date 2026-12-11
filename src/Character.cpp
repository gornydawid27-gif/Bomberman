//
// Created by gorny on 11.12.2026.
//

#include "Character.h"

Character::Character(float size, sf::Vector2f startPosition, float velocity, sf::Color color)
    : m_position{startPosition},
      m_halfSize{size},
      m_velocity{velocity}
{
    // Pozycja m_position jest środkiem kwadratowej postaci.
    m_shape.setSize({size * 2.f, size * 2.f});
    m_shape.setFillColor(color);
    m_shape.setOrigin({size, size});
}

void Character::draw(sf::RenderTarget& target)
{
    m_shape.setPosition(m_position);
    target.draw(m_shape);
}

void Character::tryMove(float dx, float dy, const Board& board)
{
    // Najpierw próbujemy ruchu po osi X
    sf::Vector2f nextPosition{m_position.x + dx, m_position.y};
    sf::FloatRect bounds{
        {nextPosition.x - m_halfSize, nextPosition.y - m_halfSize},
        {m_halfSize * 2.f, m_halfSize * 2.f}
    };

    if (board.canOccupy(bounds))
        m_position.x = nextPosition.x;

    // Potem osobno sprawdzamy oś Y
    nextPosition = {m_position.x, m_position.y + dy};
    bounds = {
        {nextPosition.x - m_halfSize, nextPosition.y - m_halfSize},
        {m_halfSize * 2.f, m_halfSize * 2.f}
    };

    if (board.canOccupy(bounds))
        m_position.y = nextPosition.y;
}
