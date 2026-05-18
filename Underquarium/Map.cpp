#include "Map.hpp"

Map::Map()
    : playArea_({ 40.0f, 80.0f }, { 720.0f, 470.0f })
    , aquariumArea_({ 610.0f, 400.0f }, { 120.0f, 120.0f })
    , fishSpawnPositions_ {
          { 110.0f, 135.0f },
          { 330.0f, 125.0f },
          { 505.0f, 185.0f },
          { 170.0f, 410.0f },
          { 420.0f, 455.0f },
          { 555.0f, 315.0f } }
{
}

void Map::draw(sf::RenderWindow& window) const
{
    sf::RectangleShape water(playArea_.size);
    water.setPosition(playArea_.position);
    water.setFillColor(sf::Color(35, 105, 140));
    water.setOutlineColor(sf::Color(130, 205, 215));
    water.setOutlineThickness(3.0f);
    window.draw(water);

    sf::RectangleShape aquarium(aquariumArea_.size);
    aquarium.setPosition(aquariumArea_.position);
    aquarium.setFillColor(sf::Color(110, 180, 90, 150));
    aquarium.setOutlineColor(sf::Color(190, 240, 160));
    aquarium.setOutlineThickness(3.0f);
    window.draw(aquarium);

    for (const auto& spawn : fishSpawnPositions_)
    {
        sf::CircleShape marker(5.0f);
        marker.setOrigin({ 5.0f, 5.0f });
        marker.setPosition(spawn);
        marker.setFillColor(sf::Color(180, 225, 235, 120));
        window.draw(marker);
    }
}

const sf::FloatRect& Map::playArea() const
{
    return playArea_;
}

const sf::FloatRect& Map::aquariumArea() const
{
    return aquariumArea_;
}

const std::vector<sf::Vector2f>& Map::fishSpawnPositions() const
{
    return fishSpawnPositions_;
}