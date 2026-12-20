//
// Created by gorny on 04.12.2026.
//

#ifndef CMAKESFMLPROJECT_GAME_H
#define CMAKESFMLPROJECT_GAME_H
#include <optional>
#include "SFML/Graphics/RenderWindow.hpp"
#include "Board.h"
#include "Bomb.h"
#include "Endscreen.h"
#include "Player.h"
#include "Enemy.h"
#include "MainMenu.h"

enum class GameState
{
    Menu,
    Playing,
    Won,
    Lost
};

class Game
{
    // Referencja do okna utworzonego w main().
    sf::RenderWindow& m_window;

    GameState m_state{GameState::Menu};
    MainMenu m_mainMenu;
    Endscreen m_endscreen;

    // Główne obiekty rozgrywki.
    Board m_board;
    Player m_player;
    std::vector<Enemy> m_enemies;

    // Optional jest pusty, dopóki gracz nie postawi bomby.
    std::optional<Bomb> m_bomb;

    // Metody pomocnicze
    bool m_spaceWasPressed{};
    sf::Vector2i getTile(const Character& character) const;

    // Obsługa zdarzeń okna, logiki gry i rysowania są rozdzielone.
    void handleEvents();
    void update();
    void draw();

    void resetGame();
    void drawGameplay();

public:

    Game(sf::RenderWindow& window);

    void run();

};




#endif //CMAKESFMLPROJECT_GAME_H
