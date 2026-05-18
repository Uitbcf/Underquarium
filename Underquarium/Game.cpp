#include "Game.hpp"
#include <optional>

Game::Game()
    : window_(sf::VideoMode({ 800u, 600u }), "Underquarium", sf::Style::Titlebar | sf::Style::Close)
    , scoreManager_("underquarium_best_score.txt")
{
    window_.setFramerateLimit(60);
    currentState_ = createState(StateId::MainMenu);
}

void Game::run()
{
    sf::Clock clock;

    while (window_.isOpen())
    {
        while (const std::optional<sf::Event> event = window_.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                quit();
            }
            else if (currentState_)
            {
                currentState_->handleEvent(*event);
            }
        }

        const float deltaSeconds = clock.restart().asSeconds();
        if (currentState_)
        {
            currentState_->update(deltaSeconds);
        }

        window_.clear(sf::Color(20, 30, 40));
        if (currentState_)
        {
            currentState_->render(window_);
        }
        window_.display();
    }
}

void Game::changeState(StateId stateId)
{
    currentState_ = createState(stateId);
}

void Game::quit()
{
    window_.close();
}

Settings& Game::settings()
{
    return settings_;
}

const Settings& Game::settings() const
{
    return settings_;
}

ScoreManager& Game::scoreManager()
{
    return scoreManager_;
}

const ScoreManager& Game::scoreManager() const
{
    return scoreManager_;
}

Audio& Game::audio()
{
    return audio_;
}

const UI& Game::ui() const
{
    return ui_;
}

sf::RenderWindow& Game::window()
{
    return window_;
}

std::unique_ptr<GameState> Game::createState(StateId stateId)
{
    switch (stateId)
    {
    case StateId::MainMenu:
        return std::make_unique<MainMenuState>(*this);

    case StateId::Settings:
        return std::make_unique<SettingsState>(*this);

    case StateId::Gameplay:
        return std::make_unique<GameplayState>(*this);

    case StateId::Scoreboard:
        return std::make_unique<ScoreboardState>(*this);

    default:
        return std::make_unique<MainMenuState>(*this);
    }
}