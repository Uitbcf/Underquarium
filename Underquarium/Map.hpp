#pragma once

#include <SFML/Graphics.hpp>
#include <vector>

class Map
{
public:
    Map();

    void draw(sf::RenderWindow& window) const;
    const sf::FloatRect& playArea() const;
    const sf::FloatRect& aquariumArea() const;
    const std::vector<sf::Vector2f>& fishSpawnPositions() const;

private:
    sf::FloatRect playArea_;
    sf::FloatRect aquariumArea_;
    std::vector<sf::Vector2f> fishSpawnPositions_;
};