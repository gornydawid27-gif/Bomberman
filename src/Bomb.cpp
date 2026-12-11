//
// Created by gorny on 05.12.2026.
//

#include "Bomb.h"

Bomb::Bomb(sf::Vector2f position, sf::Vector2f size):
m_position{position},
m_size{size},
m_armed{false},
m_exploded{false},
m_toDisappear{false}
{
    // Ciało bomby jest wyśrodkowane na m_position.
    m_shape.setSize(m_size);
    m_shape.setOrigin({m_size.x / 2.f, m_size.y / 2.f});
    m_shape.setFillColor(sf::Color::Black);

}

void Bomb::draw(sf::RenderTarget& target, const Board& board)
{
    // Rysujemy bombę; linie dodajemy tylko w stanie wybuchu.
    m_armed = true;
    m_shape.setPosition(m_position);
    target.draw(m_shape);
    if (m_exploded)
    {
        sf::RectangleShape flame{{board.getTileWidth(), board.getTileHeight()}};
        flame.setFillColor(sf::Color::Yellow);
        for (const auto& tile: m_affectedTiles)
        {
            flame.setPosition({
                tile.x * board.getTileWidth(),
                tile.y * board.getTileHeight()
            });
            target.draw(flame);
        }
    }
    else
    {
        m_shape.setPosition(m_position);
        target.draw(m_shape);
    }

}

void Bomb::update(Board& board)
{

    if (m_clock.getElapsedTime().asSeconds() >= 3.5){
        m_toDisappear = true;
        m_exploded = false;

    } else if (!m_exploded && m_clock.getElapsedTime().asSeconds() >= 2.5)
    {
        m_armed = false;
        m_exploded = true;
        explode(board);
    }

}

void Bomb::setOrigin(sf::Vector2f position)
{
    m_shape.setOrigin(position);
}

void Bomb::explode(Board& board)
{
    const int startCol = static_cast<int>(m_position.x / board.getTileWidth());
    const int startRow = static_cast<int>(m_position.y / board.getTileHeight());
    m_affectedTiles.emplace_back(startCol, startRow);
    for (auto [dx, dy] :m_directions)
    {
        for (int step = 1; step <= 2; ++step)
        {
            int column = startCol + dx * step;
            int row = startRow + dy * step;

            if (board.isDestructible(column, row))
            {
                board.destroyTile(column, row);
                break;
            }
            if (!board.isWalkable(column, row))
            {
                break;
            }

            m_affectedTiles.emplace_back(column, row);

        }
    }
}

void Bomb::clearConsequences()
{
    m_affectedTiles.clear();
}
