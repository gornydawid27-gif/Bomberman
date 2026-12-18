//
// Created by gorny on 11.12.2026.
//

#ifndef CMAKESFMLPROJECT_CHARACTER_H
#define CMAKESFMLPROJECT_CHARACTER_H
#include "SFML/Graphics.hpp"
#include "Board.h"


class Character
{
private:
    // Kształt i pozycja środka postaci na ekranie.
    sf::RectangleShape m_shape;
    sf::Vector2f m_position;

    // Połowa długości boku hitboxa oraz przesunięcie na klatkę.
    float m_halfSize;

protected:
    float m_velocity;
    // Przesuwa postać z uwzględnieniem kolizji z planszą.
    void tryMove(float dx, float dy, const Board& board);
    bool m_if_success{true};

public:
    Character(float size, sf::Vector2f startPosition, float velocity, sf::Color color);
    virtual ~Character() = default;

    void draw(sf::RenderTarget& target);

    // Ruch korzysta z Board, by nie przechodzić przez przeszkody.
    virtual void move(const Board& board) = 0;

    sf::Vector2f getPosition() const { return m_position; }

    sf::FloatRect getBounds() const;
    void setPosition(const sf::Vector2f& position);
};


#endif //CMAKESFMLPROJECT_CHARACTER_H
