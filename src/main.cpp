#include <SFML/Graphics.hpp>
#include "Game.h"
#include "MainMenu.h"

int main()
{
    // Tworzymy okno, które będzie przekazywane do całej gry.
    sf::RenderWindow window(
        sf::VideoMode({1280, 720}),
        "Bomberman",
        sf::Style::Default,
        sf::State::Windowed
    );
    Game game(window);
    game.run();
}
