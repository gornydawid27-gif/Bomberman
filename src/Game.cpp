//
// Created by gorny on 04.12.2026.
//

#include "Game.h"
#include <SFML/Window/Keyboard.hpp>



Game::Game(sf::RenderWindow& window)
    :    m_window{window},
    m_mainMenu{static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y)},
    m_endscreen{static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y)},
    m_board{15,9},
    m_player{static_cast<float>(m_board.getTileHeight() * 0.2)}
{
    window.setFramerateLimit(60);
    m_enemies.emplace_back(m_board.getTileHeight() * 0.4f, sf::Vector2f{1160.f, 120.f});
    m_enemies.emplace_back(m_board.getTileHeight() * 0.1f, sf::Vector2f{1160.f, 620.f}, 3.f, sf::Color::Blue);
}

void Game::drawGameplay()
{
    m_board.draw(m_window);
    if (m_bomb)
        m_bomb->draw(m_window, m_board);
    m_player.draw(m_window);
    for (auto& enemy : m_enemies)
        enemy.draw(m_window);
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
        if (event->is<sf::Event::Closed>())
        {
            m_window.close();
        }
        if (m_state == GameState::Menu)
        {
            if (const auto choice = m_mainMenu.handleEvents(*event))
            {
                if (*choice == 0)
                {
                    resetGame();
                    m_state = GameState::Playing;  // Play
                }
                else if (*choice == 1) m_window.close();             // Exit
            }

        }
        if (m_state == GameState::Won || m_state == GameState::Lost)
        {
            if (event->is<sf::Event::KeyPressed>())
            {
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter))
                {
                    m_state = GameState::Menu;
                }
            }
        }
    }
}

void Game::draw()
{
    m_window.clear();
    if (m_state == GameState::Menu)
    {
        drawGameplay();
        m_mainMenu.draw(m_window);
    }
    else if (m_state == GameState::Playing)
    {
        drawGameplay();
    } else if (m_state == GameState::Won || m_state == GameState::Lost)
    {
        drawGameplay();
        m_endscreen.draw(m_window);
    }
    m_window.display();
}

void Game::resetGame()
{
    m_enemies.clear();
    if (m_bomb) m_bomb = std::nullopt;
    m_player.reset();
    m_board.resetBoard();

    m_enemies.emplace_back(m_board.getTileHeight() * 0.4f, sf::Vector2f{1160.f, 120.f});
    m_enemies.emplace_back(m_board.getTileHeight() * 0.1f, sf::Vector2f{1160.f, 620.f}, 3.f, sf::Color::Blue);
}

void Game::update()
{

    if (m_state != GameState::Playing)
        return;

    m_player.move(m_board);
    for (auto& enemy : m_enemies)
        enemy.move(m_board);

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
            (static_cast<float>(getTile(m_player).x) + 0.5f) * m_board.getTileWidth(),
            (static_cast<float>(getTile(m_player).y) + 0.5f) * m_board.getTileHeight()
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
                for (int i = static_cast<int>(m_enemies.size()) - 1; i >= 0; --i)
                {
                    if (getTile(m_enemies[i]) == tile)
                        m_enemies.erase(m_enemies.begin() + i);
                }
                if (getTile(m_player) == tile)
                {
                    m_endscreen.setOutcome(false);
                    m_state = GameState::Lost;
                }
            }
        }
    }

    for (const auto& enemy : m_enemies)
    {
        if (m_player.getBounds().findIntersection(enemy.getBounds()))
        {
            m_endscreen.setOutcome(false);
            m_state = GameState::Lost;
        }
    }

    if (m_state == GameState::Playing && m_enemies.empty())
    {
        m_endscreen.setOutcome(true);
        m_state = GameState::Won;
    }

    // Zapisujemy stan klawisza na potrzeby wykrycia nowego naciśnięcia.
    m_spaceWasPressed = spaceIsPressed;
}

sf::Vector2i Game::getTile(const Character& character) const
{
    const sf::Vector2f pos = character.getPosition();
    return {
        static_cast<int>(pos.x / m_board.getTileWidth()),
        static_cast<int>(pos.y / m_board.getTileHeight())
    };
}
