//
// Created by gorny on 18.12.2026.
//

#include "Endscreen.h"

#include <iostream>


Endscreen::Endscreen(float width, float height):
text(font, "You Win!", 200),
subtext(font, "Press Enter to return to menu", 60)
{
    if (!font.openFromFile("assets/fonts/arial.ttf"))
    {
        std::cout << "Could not load font" << '\n';

    }

    shape.setFillColor(sf::Color(0,0,0,160));
    shape.setSize({width, height});

    text.setPosition({width / 2 - 450, height / 2 - 180});
    text.setFillColor(sf::Color::White);

    subtext.setPosition({width / 2 - 440, height / 2 + 100});
}

void Endscreen::setOutcome(const bool win)
{
    if (win)
    {
        text.setString("You Win!");
    } else
    {
        text.setString("You Lose!");
    }
}

void Endscreen::draw(sf::RenderWindow& window) const
{
    window.draw(shape);
    window.draw(text);
    window.draw(subtext);
}
