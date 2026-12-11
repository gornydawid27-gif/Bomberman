//
// Created by gorny on 04.12.2026.
//

#ifndef CMAKESFMLPROJECT_GAME_H
#define CMAKESFMLPROJECT_GAME_H
#include <optional>
#include "SFML/Graphics/RenderWindow.hpp"
#include "Board.h"
#include "Bomb.h"
#include "Player.h"

class Game
{
    // Referencja do okna utworzonego w main().
    sf::RenderWindow& m_window;

    // Główne obiekty rozgrywki.
    Board m_board;
    Player m_player;

    // Optional jest pusty, dopóki gracz nie postawi bomby.
    std::optional<Bomb> m_bomb;

    // Zapamiętuje stan spacji z poprzedniej klatki,
    // aby jedno przytrzymanie klawisza postawiło tylko jedną bombę.
    bool m_spaceWasPressed{};

    // Obsługa zdarzeń okna, logiki gry i rysowania są rozdzielone.
    void handleEvents();
    void update();
    void draw();

public:

    Game(sf::RenderWindow& window);

    void run();

};


#endif //CMAKESFMLPROJECT_GAME_H
