#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include "Audio.hpp"
#include "GameState.hpp"
#include "ScoreManager.hpp"
#include "Settings.hpp"
#include "UI.hpp"

class Game
{
public:
    Game();

    void run();
    void changeState(StateId stateId);
    void quit();

    Settings& settings();
    const Settings& settings() const;
    ScoreManager& scoreManager();
    const ScoreManager& scoreManager() const;
    Audio& audio();
    const UI& ui() const;
    sf::RenderWindow& window();

private:
    std::unique_ptr<GameState> createState(StateId stateId);

    sf::RenderWindow window_;
    UI ui_;
    Audio audio_;
    Settings settings_;
    ScoreManager scoreManager_;
    std::unique_ptr<GameState> currentState_;
};