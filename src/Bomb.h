//
// Created by gorny on 05.12.2026.
//

#ifndef CMAKESFMLPROJECT_BOMB_H
#define CMAKESFMLPROJECT_BOMB_H
#include "Board.h"
#include "SFML/Graphics.hpp"
#include "SFML/System/Vector2.hpp"


class Bomb
{
    // Pozycja środka bomby i jej rozmiar.
    sf::Vector2f m_position;
    sf::Vector2f m_size;
    sf::RectangleShape m_shape;
    std::vector<sf::Vector2i> m_affectedTiles;
    std::vector<sf::Vector2f> m_directions = {
        {1,0}, //prawo
        {-1,0}, //lewo
        {0,1}, //dół
        {0,-1}, //góra
    };

    // Stany bomby: lont, wybuch i zakończenie efektu.
    bool m_armed;
    bool m_exploded;
    bool m_toDisappear;

    // Odmierza czas od utworzenia bomby.
    sf::Clock m_clock;

    void explode(Board& board);
    void clearConsequences();

public:
    Bomb(sf::Vector2f position, sf::Vector2f size);

    void draw(sf::RenderTarget& target, const Board& board) const;

    void update(Board& board);


    bool isArmed() const {return m_armed;}
    bool isExploded() const {return m_exploded;}
    bool isToDisappear() const {return m_toDisappear;}
    sf::Vector2f getPosition() const {return m_position;}
    sf::Vector2f getSize() const {return m_size;}
    const std::vector<sf::Vector2i>& getAffectedTiles() const {return m_affectedTiles;}

    void setOrigin(sf::Vector2f origin);


};


#endif //CMAKESFMLPROJECT_BOMB_H
