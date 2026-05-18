#include "Fish.hpp"

Fish::Fish(sf::Vector2f position)
{
    body_.setRadius(14.0f);
    body_.setOrigin({ 14.0f, 14.0f });
    body_.setFillColor(sf::Color(245, 145, 75));
    body_.setOutlineColor(sf::Color(255, 225, 150));
    body_.setOutlineThickness(2.0f);
    body_.setPosition(position);
}

void Fish::setPosition(sf::Vector2f position)
{
    body_.setPosition(position);
}

sf::Vector2f Fish::position() const
{
    return body_.getPosition();
}

sf::FloatRect Fish::bounds() const
{
    return body_.getGlobalBounds();
}

void Fish::draw(sf::RenderWindow& window) const
{
    window.draw(body_);
}