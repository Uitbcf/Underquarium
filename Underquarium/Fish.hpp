#pragma once

#include <SFML/Graphics.hpp>

class Fish
{
public:
    explicit Fish(sf::Vector2f position);

    void setPosition(sf::Vector2f position);
    sf::Vector2f position() const;
    sf::FloatRect bounds() const;
    void draw(sf::RenderWindow& window) const;

private:
    sf::CircleShape body_;
};