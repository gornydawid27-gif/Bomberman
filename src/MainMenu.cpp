//
// Created by gorny on 16.12.2026.
//

#include "MainMenu.h"
#include <iostream>



MainMenu::MainMenu(float width, float height):
bombermanText(font, "Bomberman", 150)
{

    if (!font.openFromFile("assets/fonts/arial.ttf"))
    {
        std::cout << "Could not load font" << '\n';

    }

    shape.setSize({width, height});
    shape.setFillColor(sf::Color{0,0,0,60});

    bombermanText.setFillColor(sf::Color::White);
    bombermanText.setPosition({width / 2 - 400, height / 2 - 280});

    mainMenu.emplace_back(font, "Play", 100);
    mainMenu[0].setFillColor(sf::Color::Yellow);
    mainMenu[0].setPosition({width / 2 - 200, height / 2 - 50});

    mainMenu.emplace_back(font, "Exit", 100);
    mainMenu[1].setFillColor(sf::Color::White);
    mainMenu[1].setPosition({width / 2 - 200, height / 2 + 100});

    MainMenuSelected = 0;
}

MainMenu::~MainMenu()
= default;

void MainMenu::draw(sf::RenderWindow& window)
{
    window.draw(shape);
    for (int i = 0; i < 2; i++)
    {
        window.draw(mainMenu[i]);
    }
    window.draw(bombermanText);

}

void MainMenu::MoveUp()
{
    mainMenu[MainMenuSelected].setFillColor(sf::Color::White);
    MainMenuSelected--;
    if (MainMenuSelected == -1)
    {
        MainMenuSelected = 1;
    }
    mainMenu[MainMenuSelected].setFillColor(sf::Color::Yellow);
}

void MainMenu::MoveDown()
{
    if (MainMenuSelected + 1 <= 2)
    {
        mainMenu[MainMenuSelected].setFillColor(sf::Color::White);
        MainMenuSelected++;
        if (MainMenuSelected == 2)
        {
            MainMenuSelected = 0;
        }
        mainMenu[MainMenuSelected].setFillColor(sf::Color::Yellow);
    }
}


std::optional<int> MainMenu::handleEvents(const sf::Event& event)
{
    if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>())
    {
        if (keyPressed->code == sf::Keyboard::Key::Up)
            MoveUp();
        else if (keyPressed->code == sf::Keyboard::Key::Down)
            MoveDown();
        else if (keyPressed->code == sf::Keyboard::Key::Enter)
            return MainMenuSelected;
    }
    return std::nullopt;
}





