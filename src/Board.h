//
// Created by gorny on 04.12.2026.
//

#ifndef CMAKESFMLPROJECT_BOARD_H
#define CMAKESFMLPROJECT_BOARD_H
#include <string>
#include <vector>
#include "Tile.h"

class Board
{
    // Wymiary siatki podane w liczbie kafelków.
    int m_columns;
    int m_rows;

    // Rozmiar pojedynczego kafelka w pikselach.
    float m_tileWidth;
    float m_tileHeight;
    const sf::Vector2f m_tileSize;

    const std::vector<std::string> m_layout;

    // Kafelki są przechowywane jako [wiersz][kolumna].
    std::vector<std::vector<Tile>> m_tiles;

public:
    Board(int columns, int rows);
    void draw(sf::RenderTarget& target);

    bool isDestructible(int column, int row);
    void destroyTile(int column, int row);

    // Zapytania o przechodniość kafelka i możliwość zajęcia obszaru.
    bool isWalkable(int column, int row) const;
    bool canOccupy(const sf::FloatRect& playerBounds) const;

    // Rozmiary potrzebne m.in. do przeliczania pikseli na kafelki.
    float getTileWidth() const { return m_tileWidth; }
    float getTileHeight() const { return m_tileHeight; }

    void resetBoard();
};


#endif //CMAKESFMLPROJECT_BOARD_H
