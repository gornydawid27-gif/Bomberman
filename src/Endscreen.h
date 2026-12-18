//
// Created by gorny on 18.12.2026.
//

#ifndef CMAKESFMLPROJECT_ENDSCREEN_H
#define CMAKESFMLPROJECT_ENDSCREEN_H
#include "SFML/Graphics/Font.hpp"
#include "SFML/Graphics/RectangleShape.hpp"
#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Graphics/Text.hpp"
#include "SFML/Window/Event.hpp"


class Endscreen
{
    sf::RectangleShape shape;
    sf::Font font;
    sf::Text text;
    sf::Text subtext;


public:
    Endscreen(float width, float height);

    std::optional<int> handleEvents(const sf::Event& event);
    void setOutcome(bool win);
    void draw(sf::RenderWindow& window) const;

};


#endif //CMAKESFMLPROJECT_ENDSCREEN_H
