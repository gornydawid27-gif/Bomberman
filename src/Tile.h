//
// Created by gorny on 04.12.2026.
//

#ifndef CMAKESFMLPROJECT_TILE_H
#define CMAKESFMLPROJECT_TILE_H
#include <SFML/Graphics.hpp>

class Tile
{
    // Informacje o przechodniości pola i możliwości jego zniszczenia.
    bool m_walkable;
    bool m_destructible;

    // Wizualny prostokąt kafelka.
    sf::RectangleShape m_shape;
    sf::Vector2f m_size;

public:
    Tile(bool walkable, bool destructible, sf::Vector2f size);

    bool is_walkable() const {return m_walkable;}
    bool is_destructible() const {return m_destructible;}
    void draw(sf::RenderTarget& target, float posX, float posY);
    void destroy();
};


#endif //CMAKESFMLPROJECT_TILE_H
