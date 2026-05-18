#include "UI.hpp"
#include <array>
#include <stdexcept>

UI::UI()
{
    const std::array<std::string, 5> candidates {
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/calibri.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/Library/Fonts/Arial.ttf"
    };

    for (const auto& path : candidates) {
        if (font_.openFromFile(path))
        {
            hasFont_ = true;
            break;
        }
    }
}

const sf::Font& UI::font() const
{
    return font_;
}

bool UI::hasFont() const
{
    return hasFont_;
}

sf::Text UI::makeText(const std::string& value, unsigned int size, sf::Vector2f position, sf::Color color) const
{
    if (!hasFont_)
    {
        throw std::runtime_error("No usable font was found for SFML text rendering.");
    }

    sf::Text text(font_, value, size);
    text.setFillColor(color);
    text.setPosition(position);
    return text;
}

void UI::drawCenteredText(sf::RenderWindow& window, const std::string& value, unsigned int size, float y, sf::Color color) const
{
    auto text = makeText(value, size, { 0.0f, y }, color);
    const sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    text.setPosition({ static_cast<float>(window.getSize().x) / 2.0f, y });
    window.draw(text);
}

void UI::drawMenu(sf::RenderWindow& window, const std::vector<std::string>& items, std::size_t selectedIndex, float startY) const
{
    for (std::size_t index = 0; index < items.size(); ++index)
    {
        const bool selected = index == selectedIndex;
        const auto color = selected
            ? sf::Color(255, 220, 95)
            : sf::Color::White;
        const std::string prefix = selected ? "> " : "  ";
        drawCenteredText(window, prefix + items[index], 28, startY + static_cast<float>(index) * 48.0f, color);
    }
}