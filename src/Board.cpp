//
// Created by gorny on 04.12.2026.
//

#include "Board.h"
#include "Tile.h"
#include <string>

Board::Board(int columns, int rows):
m_columns{columns},
m_rows{rows}
{
    m_tileWidth = 1280.f / static_cast<float>(m_columns);
    m_tileHeight = 720.f / static_cast<float>(m_rows);

    const sf::Vector2f tileSize{m_tileWidth, m_tileHeight};

    // '#' = ściana niezniszczalna, 'B' = blok zniszczalny, '.' = trawa
    const std::vector<std::string> layout = {
        "###############",
        "#..B.B.B.B.B..#",
        "#.#B#.#B#.#B#.#",
        "#.BB.BB.BB.BB.#",
        "#.#.#B#.#B#.#B#",
        "#.BB.BB.BB.BB.#",
        "#.#B#.#B#.#B#.#",
        "#..B.B.B.B.B..#",
        "###############"
    };

    for (int y = 0; y < m_rows; ++y)
    {
        std::vector<Tile> row;

        for (int x = 0; x < m_columns; ++x)
        {
            const char cell = layout[y][x];
            if (cell == '#')
                row.emplace_back(false, false, tileSize); // nieprzechodnia ściana
            else if (cell == 'B')
                row.emplace_back(false, true, tileSize);  // zniszczalny blok
            else
                row.emplace_back(true, false, tileSize);  // trawa
        }

        m_tiles.push_back(std::move(row));
    }
}

void Board::draw(sf::RenderTarget& target)
{
    // Rysujemy wiersz po wierszu; pozycję kafelka wyznaczają jego indeksy.
    for (int y = 0; y < m_rows; y++)
    {
        for (int x = 0; x < m_columns; x++)
        {
            m_tiles[y][x].draw(target, m_tileWidth * x, m_tileHeight * y);
        }
    }
}

bool Board::isWalkable(int column, int row) const
{
    // Poza planszą traktujemy pola jak nieprzechodnie.
    if (column < 0 || column >= m_columns || row < 0 || row >= m_rows)
    {
        return false;
    }

    return m_tiles[row][column].is_walkable();
}

bool Board::canOccupy(const sf::FloatRect& playerBounds) const
{
    // Gracz nie może wyjść poza prostokąt planszy.
    if (playerBounds.position.x < 0.f ||
        playerBounds.position.y < 0.f ||
        playerBounds.position.x + playerBounds.size.x > m_columns * m_tileWidth ||
        playerBounds.position.y + playerBounds.size.y > m_rows * m_tileHeight)
    {
        return false;
    }

    // Sprawdzamy prostokąt gracza względem wszystkich nieprzechodnich kafelków.
    for (int y = 0; y < m_rows; ++y)
    {
        for (int x = 0; x < m_columns; ++x)
        {
            if (m_tiles[y][x].is_walkable())
                continue;

            // Pozycję pola obliczamy z jego kolumny i wiersza.
            const sf::FloatRect tileBounds{
                {x * m_tileWidth, y * m_tileHeight},
                {m_tileWidth, m_tileHeight}
            };

            if (playerBounds.findIntersection(tileBounds).has_value())
                return false;
        }
    }

    return true;
}

void Board::destroyTile(int column, int row)
{
    if (column < 0 || column >= m_columns || row < 0 || row >= m_rows)
        return;
    m_tiles[row][column].destroy();
}

bool Board::isDestructible(int column, int row)
{
    if (column < 0 || column >= m_columns || row < 0 || row >= m_rows)
        return false;
    return m_tiles[row][column].is_destructible();
}