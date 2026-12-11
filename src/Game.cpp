//
// Created by gorny on 04.12.2026.
//

#include "Game.h"
#include <SFML/Window/Keyboard.hpp>


Game::Game(sf::RenderWindow& window)
    :    m_window{window},
    m_board{15,9},
    m_player{static_cast<float>(m_board.getTileHeight() * 0.2)}
{
    window.setFramerateLimit(60);


}

void Game::run()
{
    // Każda klatka: zdarzenia, logika, a na końcu rysowanie.
    while (m_window.isOpen())
    {
        handleEvents();
        update();
        draw();
    }
}

void Game::handleEvents()
{
    while (const std::optional event = m_window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            m_window.close();
        }
    }
}

void Game::draw()
{
    // Czyścimy poprzednią klatkę i rysujemy obiekty od tła do pierwszego planu.
    m_window.clear();
    m_board.draw(m_window);
    if (m_bomb)
        m_bomb->draw(m_window, m_board);
    m_player.draw(m_window);
    m_window.display();
}

void Game::update()
{
    // Przekazujemy planszę graczowi, aby mógł sprawdzać kolizje.
    m_player.move(m_board);
    // Zamieniamy pozycję gracza w pikselach na indeks kafelka.
    const sf::Vector2f playerPosition = m_player.getPosition();
    const int column = static_cast<int>(playerPosition.x / m_board.getTileWidth());
    const int row = static_cast<int>(playerPosition.y / m_board.getTileHeight());
    const sf::Vector2i playerTile{column, row};

    const bool spaceIsPressed =
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space);

    if (spaceIsPressed && !m_spaceWasPressed && !m_bomb)
    {
        // Rozmiar bomby jest proporcjonalny do rozmiaru kafelka.
        const sf::Vector2f bombSize{
            m_board.getTileWidth() * 0.2f,
            m_board.getTileHeight() * 0.2f
        };


        // Bomba pojawia się na środku kafelka, na którym stoi gracz.
        const sf::Vector2f tileCenter{
            (column + 0.5f) * m_board.getTileWidth(),
            (row + 0.5f) * m_board.getTileHeight()
        };

        m_bomb.emplace(tileCenter, bombSize);

    }

    // Po zakończeniu cyklu bomby usuwamy ją z optional.
    if (m_bomb && m_bomb->isToDisappear())
    {
        m_bomb.reset();
    }

    // Aktualizujemy stan wybuchu
    if (m_bomb)
    {
        m_bomb->update(m_board);

        if (m_bomb->isExploded()){
            for (const auto& tile: m_bomb->getAffectedTiles())
            {
                if (tile == playerTile)
                {
                    // Śmierć gracza i koniec gry
                    m_window.close();
                }
            }
        }
    }


    // Zapisujemy stan klawisza na potrzeby wykrycia nowego naciśnięcia.
    m_spaceWasPressed = spaceIsPressed;
}
