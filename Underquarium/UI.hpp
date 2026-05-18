#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

class UI
{
public:
    UI();

    const sf::Font& font() const;
    bool hasFont() const;

    sf::Text makeText(const std::string& value, unsigned int size, sf::Vector2f position,
        sf::Color color = sf::Color::White) const;
    void drawCenteredText(sf::RenderWindow& window, const std::string& value, unsigned int size,
        float y, sf::Color color = sf::Color::White) const;
    void drawMenu(sf::RenderWindow& window, const std::vector<std::string>& items,
        std::size_t selectedIndex, float startY) const;

private:
    sf::Font font_;
    bool hasFont_ { false };
};