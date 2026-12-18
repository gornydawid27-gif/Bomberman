//
// Created by gorny on 16.12.2026.
//

#ifndef CMAKESFMLPROJECT_MAINMENU_H
#define CMAKESFMLPROJECT_MAINMENU_H
#include "SFML/Graphics/Font.hpp"
#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Graphics/Text.hpp"
#include <SFML/Window/Keyboard.hpp>
#include <vector>
#include <optional>

#include "SFML/Graphics/RectangleShape.hpp"

class MainMenu
{
public:
    MainMenu(float width, float height);

    void draw(sf::RenderWindow& window);

    std::optional<int> handleEvents(const sf::Event& event);

    int MainMenuPressed() const
    {
        return MainMenuSelected;

    }

    ~MainMenu();

    private:
    int MainMenuSelected;
    sf::Font font;
    std::vector<sf::Text> mainMenu;
    sf::Text bombermanText;
    sf::RectangleShape shape;

    void MoveUp();
    void MoveDown();

};


#endif //CMAKESFMLPROJECT_MAINMENU_H
