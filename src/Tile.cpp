//
// Created by gorny on 04.12.2026.
//

#include "Tile.h"

Tile::Tile(bool walkable, bool destructible, sf::Vector2f size):
m_walkable{walkable},
m_destructible{destructible}
{
    // Rozmiar kafelka ustala Board.
    m_shape.setSize(size);
};

void Tile::draw(sf::RenderTarget& target, float posX, float posY)
{
    // Board podaje pozycję wynikającą z indeksu kafelka.
    m_shape.setPosition({posX, posY});

    // Kolor pokazuje, czy pole jest niszczalne, blokujące czy przechodnie.
    if (m_destructible)
    {
        m_shape.setFillColor(sf::Color::Red);
    } else if (!m_walkable) {
        m_shape.setFillColor(sf::Color::Black);
    } else
    {
        m_shape.setFillColor({86, 125, 70});
    }
    target.draw(m_shape);
}

void Tile::destroy()
{
    m_destructible = false;
    m_walkable = true;
}
