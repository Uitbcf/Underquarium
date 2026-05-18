#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <random>
#include <string>
#include <vector>
#include "Fish.hpp"
#include "Map.hpp"
#include "Player.hpp"
#include "Timer.hpp"

class Game;

enum class StateId
{
    MainMenu,
    Settings,
    Gameplay,
    Scoreboard
};

class GameState
{
public:
    explicit GameState(Game& game);
    virtual ~GameState() = default;

    GameState(const GameState&) = delete;
    GameState& operator=(const GameState&) = delete;

    virtual void handleEvent(const sf::Event& event) = 0;
    virtual void update(float deltaSeconds) = 0;
    virtual void render(sf::RenderWindow& window) = 0;

protected:
    Game& game_;
};

class MainMenuState final : public GameState
{
public:
    explicit MainMenuState(Game& game);
    void handleEvent(const sf::Event& event) override;
    void update(float deltaSeconds) override;
    void render(sf::RenderWindow& window) override;

private:
    std::vector<std::string> items_;
    std::size_t selectedIndex_ { 0 };
};

class SettingsState final : public GameState
{
public:
    explicit SettingsState(Game& game);
    void handleEvent(const sf::Event& event) override;
    void update(float deltaSeconds) override;
    void render(sf::RenderWindow& window) override;

private:
    std::size_t selectedIndex_ { 0 };
};

class ScoreboardState final : public GameState
{
public:
    explicit ScoreboardState(Game& game);
    void handleEvent(const sf::Event& event) override;
    void update(float deltaSeconds) override;
    void render(sf::RenderWindow& window) override;
};

class GameplayState final : public GameState
{
public:
    explicit GameplayState(Game& game);
    void handleEvent(const sf::Event& event) override;
    void update(float deltaSeconds) override;
    void render(sf::RenderWindow& window) override;

private:
    enum class PlayStatus {
        Playing,
        ReactionCheck,
        Won,
        Lost
    };

    void spawnFish();
    void startReactionCheck();
    void finishReactionCheck(bool success);
    void deliverFishIfPossible();
    void drawHud(sf::RenderWindow& window);
    void drawReactionCheck(sf::RenderWindow& window);
    void drawEndScreen(sf::RenderWindow& window);
    bool isInteractionKey(sf::Keyboard::Key key) const;
    char keyToChar(sf::Keyboard::Key key) const;
    sf::Keyboard::Key randomReactionKey();

    Map map_;
    Player player_;
    std::unique_ptr<Fish> fish_;
    Timer timer_;
    PlayStatus status_ { PlayStatus::Playing };
    bool carryingFish_ { false };
    int deliveredFish_ { 0 };
    int totalFish_ { 5 };
    int failedStreak_ { 0 };
    float finalScore_ { 0.0f };
    bool savedBest_ { false };
    sf::Keyboard::Key requiredKey_ { sf::Keyboard::Key::W };
    float reactionElapsed_ { 0.0f };
    std::mt19937 rng_;
};