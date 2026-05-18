#include "Player.hpp"
#include <algorithm>
#include <cmath>

Player::Player()
{
    body_.setSize({ 32.0f, 32.0f });
    body_.setOrigin({ 16.0f, 16.0f });
    body_.setFillColor(sf::Color(230, 240, 250));
    body_.setOutlineColor(sf::Color(60, 70, 90));
    body_.setOutlineThickness(2.0f);
    reset({ 95.0f, 480.0f });
}

void Player::reset(sf::Vector2f position)
{
    body_.setPosition(position);
}

void Player::update(float deltaSeconds, const sf::FloatRect& bounds, bool carryingFish)
{
    sf::Vector2f direction { 0.0f, 0.0f };

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
    {
        direction.y -= 1.0f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
    {
        direction.y += 1.0f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
    {
        direction.x -= 1.0f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
    {
        direction.x += 1.0f;
    }

    const float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    if (length > 0.0f)
    {
        direction.x /= length;
        direction.y /= length;
    }

    const float speed = carryingFish
        ? carryingSpeed_
        : normalSpeed_;
    sf::Vector2f next = body_.getPosition() + direction * speed * deltaSeconds;
    next.x = std::clamp(next.x, bounds.position.x + 16.0f, bounds.position.x + bounds.size.x - 16.0f);
    next.y = std::clamp(next.y, bounds.position.y + 16.0f, bounds.position.y + bounds.size.y - 16.0f);
    body_.setPosition(next);
}

void Player::draw(sf::RenderWindow& window) const
{
    window.draw(body_);

    sf::CircleShape net(12.0f);
    net.setOrigin({ 12.0f, 12.0f });
    net.setPosition(fishCarryPosition());
    net.setFillColor(sf::Color::Transparent);
    net.setOutlineColor(sf::Color(210, 230, 245));
    net.setOutlineThickness(2.0f);
    window.draw(net);
}

sf::Vector2f Player::position() const
{
    return body_.getPosition();
}

sf::FloatRect Player::bounds() const
{
    return body_.getGlobalBounds();
}

sf::Vector2f Player::fishCarryPosition() const
{
    return (body_.getPosition() + sf::Vector2f(26.0f, -18.0f));
}