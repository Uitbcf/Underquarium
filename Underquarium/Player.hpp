#pragma once

#include <SFML/Graphics.hpp>

class Player
{
public:
    Player();

    void reset(sf::Vector2f position);
    void update(float deltaSeconds, const sf::FloatRect& bounds, bool carryingFish);
    void draw(sf::RenderWindow& window) const;

    sf::Vector2f position() const;
    sf::FloatRect bounds() const;
    sf::Vector2f fishCarryPosition() const;

private:
    sf::RectangleShape body_;
    float normalSpeed_ { 210.0f };
    float carryingSpeed_ { 130.0f };
};