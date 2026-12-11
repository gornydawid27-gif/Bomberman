#include <SFML/Graphics.hpp>
#include "Game.h"

int main()
{
    // Tworzymy okno, które będzie przekazywane do całej gry.
    sf::RenderWindow window(
        sf::VideoMode({1280, 720}),
        "Bomberman",
        sf::Style::Default,
        sf::State::Windowed
    );

    // Obiekt Game zarządza planszą, graczem i przebiegiem rozgrywki.
    Game game(window);

    // Uruchamiamy główną pętlę gry.
    game.run();
}
