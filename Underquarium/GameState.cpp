#include "GameState.hpp"
#include "Game.hpp"
#include <array>
#include <algorithm>
#include <iomanip>
#include <sstream>

namespace
{
float distanceSquared(sf::Vector2f first, sf::Vector2f second)
{
    const sf::Vector2f delta = first - second;
    return delta.x * delta.x + delta.y * delta.y;
}

std::string formatSeconds(float seconds)
{
    std::ostringstream output;
    output << std::fixed << std::setprecision(2) << seconds << " s";
    return output.str();
}

std::string formatMultiplier(float multiplier)
{
    std::ostringstream output;
    output << std::fixed << std::setprecision(2) << multiplier;
    return output.str();
}
}

GameState::GameState(Game& game)
    : game_(game)
{
}

MainMenuState::MainMenuState(Game& game)
    : GameState(game)
    , items_ { "Start game", "Settings", "Scoreboard", "Exit" }
{
}

void MainMenuState::handleEvent(const sf::Event& event)
{
    const auto* keyPressed = event.getIf<sf::Event::KeyPressed>();
    if (!keyPressed)
    {
        return;
    }

    const sf::Keyboard::Key code = keyPressed->code;

    switch (code)
    {
    case sf::Keyboard::Key::W:
    case sf::Keyboard::Key::Up:
        selectedIndex_ = selectedIndex_ == 0
            ? items_.size() - 1
            : selectedIndex_ - 1;
        break;

    case sf::Keyboard::Key::S:
    case sf::Keyboard::Key::Down:
        selectedIndex_ = (selectedIndex_ + 1) % items_.size();
        break;

    case sf::Keyboard::Key::Enter:
    case sf::Keyboard::Key::Space:
        switch (selectedIndex_)
        {
        case 0:
            game_.changeState(StateId::Gameplay);
            break;

        case 1:
            game_.changeState(StateId::Settings);
            break;

        case 2:
            game_.changeState(StateId::Scoreboard);
            break;

        default:
            game_.quit();
            break;
        }
        break;

    default:
        break;
    }
}

void MainMenuState::update(float)
{
}

void MainMenuState::render(sf::RenderWindow& window)
{
    game_.ui().drawCenteredText(window, "UNDERQUARIUM", 60, 115.0f, sf::Color(140, 220, 240));
    game_.ui().drawCenteredText(window, "WASD to move options, Space/Enter to select", 20, 170.0f, sf::Color(220, 230, 240));
    game_.ui().drawMenu(window, items_, selectedIndex_, 250.0f);
}

SettingsState::SettingsState(Game& game)
    : GameState(game)
{
}

void SettingsState::handleEvent(const sf::Event& event)
{
    const auto* keyPressed = event.getIf<sf::Event::KeyPressed>();
    if (!keyPressed)
    {
        return;
    }

    const sf::Keyboard::Key code = keyPressed->code;

    switch (code)
    {
    case sf::Keyboard::Key::W:
    case sf::Keyboard::Key::Up:
        selectedIndex_ = selectedIndex_ == 0
            ? 2
            : selectedIndex_ - 1;
        break;

    case sf::Keyboard::Key::S:
    case sf::Keyboard::Key::Down:
        selectedIndex_ = (selectedIndex_ + 1) % 3;
        break;

    case sf::Keyboard::Key::Enter:
    case sf::Keyboard::Key::Space:
        switch (selectedIndex_)
        {
        case 0:
            game_.settings().nextDifficulty();
            break;

        case 1:
            game_.settings().toggleSound();
            break;

        default:
            game_.changeState(StateId::MainMenu);
            break;
        }
        break;

    case sf::Keyboard::Key::Escape:
        game_.changeState(StateId::MainMenu);
        break;

    default:
        break;
    }
}

void SettingsState::update(float)
{
}

void SettingsState::render(sf::RenderWindow& window)
{
    std::vector<std::string> items {
        "Difficulty: " + game_.settings().difficultyName(),
        std::string("Sound: ") + (game_.settings().soundEnabled()
            ? "On"
            : "Off"),
        "Back"
    };

    game_.ui().drawCenteredText(window, "SETTINGS", 50, 115.0f, sf::Color(135, 225, 235));
    game_.ui().drawMenu(window, items, selectedIndex_, 235.0f);

    const Settings& settings = game_.settings();
    game_.ui().drawCenteredText(window,
        "Reaction: " + formatSeconds(settings.reactionTimeLimit()) +
        " | Fail limit: " + std::to_string(settings.failLimit()) +
        " | Score multiplier: x" + formatMultiplier(settings.scoreMultiplier()),
        20, 455.0f, sf::Color(220, 230, 240));
}

ScoreboardState::ScoreboardState(Game& game)
    : GameState(game)
{
}

void ScoreboardState::handleEvent(const sf::Event& event)
{
    const auto* keyPressed = event.getIf<sf::Event::KeyPressed>();
    if (keyPressed &&
        (keyPressed->code == sf::Keyboard::Key::Escape || keyPressed->code == sf::Keyboard::Key::Enter)) {
        game_.changeState(StateId::MainMenu);
    }
}

void ScoreboardState::update(float)
{
}

void ScoreboardState::render(sf::RenderWindow& window)
{
    game_.ui().drawCenteredText(window, "SCOREBOARD", 45, 125.0f, sf::Color(135, 225, 235));
    game_.ui().drawCenteredText(window, "Best final score: " + game_.scoreManager().formattedBestScore(),
        30, 260.0f, sf::Color::White);
    game_.ui().drawCenteredText(window, "Lower time is better. Press Enter or Esc to return.",
        20, 360.0f, sf::Color(220, 230, 240));
}

GameplayState::GameplayState(Game& game)
    : GameState(game)
    , rng_(std::random_device {}())
{
    player_.reset({ 95.0f, 480.0f });
    spawnFish();
    timer_.start();
}

void GameplayState::handleEvent(const sf::Event& event)
{
    const auto* keyPressed = event.getIf<sf::Event::KeyPressed>();
    if (!keyPressed)
    {
        return;
    }

    const sf::Keyboard::Key code = keyPressed->code;

    if (code == sf::Keyboard::Key::Escape)
    {
        game_.changeState(StateId::MainMenu);
        return;
    }

    switch (status_)
    {
    case PlayStatus::Playing:
        if (!carryingFish_ && fish_ && isInteractionKey(code) &&
            distanceSquared(player_.position(), fish_->position()) <= 55.0f * 55.0f)
        {
            startReactionCheck();
        }
        break;

    case PlayStatus::ReactionCheck:
        if (code == requiredKey_)
        {
            finishReactionCheck(true);
        }
        else
        {
            switch (code)
            {
            case sf::Keyboard::Key::W:
            case sf::Keyboard::Key::A:
            case sf::Keyboard::Key::S:
            case sf::Keyboard::Key::D:
                finishReactionCheck(false);
                break;

            default:
                break;
            }
        }
        break;

    case PlayStatus::Won:
    case PlayStatus::Lost:
        switch (code)
        {
        case sf::Keyboard::Key::Enter:
        case sf::Keyboard::Key::Space:
            game_.changeState(StateId::MainMenu);
            break;

        default:
            break;
        }
        break;
    }
}

void GameplayState::update(float deltaSeconds)
{
    if (status_ == PlayStatus::Playing)
    {
        player_.update(deltaSeconds, map_.playArea(), carryingFish_);
        if (carryingFish_ && fish_)
        {
            fish_->setPosition(player_.fishCarryPosition());
            deliverFishIfPossible();
        }
    }
    else if (status_ == PlayStatus::ReactionCheck)
    {
        reactionElapsed_ += deltaSeconds * game_.settings().reactionCursorSpeed();
        if (reactionElapsed_ >= game_.settings().reactionTimeLimit())
        {
            finishReactionCheck(false);
        }
    }
}

void GameplayState::render(sf::RenderWindow& window)
{
    map_.draw(window);

    if (fish_)
    {
        fish_->draw(window);
    }

    player_.draw(window);

    drawHud(window);

    if (status_ == PlayStatus::ReactionCheck)
    {
        drawReactionCheck(window);
    }
    else if (status_ == PlayStatus::Won || status_ == PlayStatus::Lost)
    {
        drawEndScreen(window);
    }
}

void GameplayState::spawnFish()
{
    const auto& spawns = map_.fishSpawnPositions();
    if (spawns.empty())
    {
        return;
    }

    std::uniform_int_distribution<std::size_t> distribution(0, spawns.size() - 1);
    sf::Vector2f chosen = spawns[distribution(rng_)];

    if (fish_)
    {
        for (int attempt = 0; attempt < 8 && distanceSquared(chosen, fish_->position()) < 5.f; ++attempt)
        {
            chosen = spawns[distribution(rng_)];
        }
    }

    fish_ = std::make_unique<Fish>(chosen);
}

void GameplayState::startReactionCheck()
{
    requiredKey_ = randomReactionKey();
    reactionElapsed_ = 0.0f;
    status_ = PlayStatus::ReactionCheck;
}

void GameplayState::finishReactionCheck(bool success)
{
    if (success)
    {
        game_.audio().playSuccess(game_.settings().soundEnabled());
        carryingFish_ = true;
        failedStreak_ = 0;
        if (fish_)
        {
            fish_->setPosition(player_.fishCarryPosition());
        }
        status_ = PlayStatus::Playing;
        return;
    }

    carryingFish_ = false;
    fish_.reset();
    ++failedStreak_;
    game_.audio().playFailure(game_.settings().soundEnabled());

    if (failedStreak_ >= game_.settings().failLimit())
    {
        timer_.stop();
        status_ = PlayStatus::Lost;
    }
    else
    {
        spawnFish();
        status_ = PlayStatus::Playing;
    }
}

void GameplayState::deliverFishIfPossible()
{
    if (!map_.aquariumArea().findIntersection(player_.bounds()))
    {
        return;
    }

    carryingFish_ = false;
    fish_.reset();
    ++deliveredFish_;
    game_.audio().playDelivery(game_.settings().soundEnabled());

    if (deliveredFish_ >= totalFish_)
    {
        timer_.stop();
        finalScore_ = timer_.elapsedSeconds() * game_.settings().scoreMultiplier();
        savedBest_ = game_.scoreManager().saveIfBest(finalScore_);
        status_ = PlayStatus::Won;
    }
    else
    {
        spawnFish();
    }
}

void GameplayState::drawHud(sf::RenderWindow& window)
{
    const auto& ui = game_.ui();
    window.draw(ui.makeText("Aquarium", 18, { 630.0f, 485.0f }, sf::Color(220, 250, 200)));
    window.draw(ui.makeText("Time: " + formatSeconds(timer_.elapsedSeconds()), 18, { 46.0f, 22.0f }));
    window.draw(ui.makeText("Fish: " + std::to_string(deliveredFish_) + "/" + std::to_string(totalFish_),
        18, { 190.0f, 22.0f }));
    window.draw(ui.makeText("Failed streak: " + std::to_string(failedStreak_) + "/" +
        std::to_string(game_.settings().failLimit()), 18, { 300.0f, 22.0f }));
    window.draw(ui.makeText("E/Space near fish: reaction check", 18, { 480.0f, 22.0f }, sf::Color(205, 225, 230)));
}

void GameplayState::drawReactionCheck(sf::RenderWindow& window)
{
    sf::RectangleShape panel({ 420.0f, 150.0f });
    panel.setOrigin({ 210.0f, 75.0f });
    panel.setPosition({ 400.0f, 300.0f });
    panel.setFillColor(sf::Color(15, 35, 45, 235));
    panel.setOutlineColor(sf::Color(135, 225, 235));
    panel.setOutlineThickness(2.0f);
    window.draw(panel);

    const std::string key(1, keyToChar(requiredKey_));
    game_.ui().drawCenteredText(window, "REACTION CHECK", 24, 255.0f, sf::Color(255, 220, 95));
    game_.ui().drawCenteredText(window, "Press " + key, 42, 305.0f, sf::Color::White);

    const float limit = game_.settings().reactionTimeLimit();
    const float ratio = std::clamp(1.0f - reactionElapsed_ / limit, 0.0f, 1.0f);

    sf::RectangleShape barBack({ 310.0f, 14.0f });
    barBack.setPosition({ 245.0f, 360.0f });
    barBack.setFillColor(sf::Color(65, 85, 100));
    window.draw(barBack);

    sf::RectangleShape barFill({ 310.0f * ratio, 14.0f });
    barFill.setPosition({ 245.0f, 360.0f });
    barFill.setFillColor(sf::Color(255, 140, 95));
    window.draw(barFill);
}

void GameplayState::drawEndScreen(sf::RenderWindow& window)
{
    sf::RectangleShape panel({ 500.0f, 215.0f });
    panel.setOrigin({ 250.0f, 107.5f });
    panel.setPosition({ 400.0f, 300.0f });
    panel.setFillColor(sf::Color(15, 35, 50, 240));
    panel.setOutlineColor(status_ == PlayStatus::Won
        ? sf::Color(190, 240, 160)
        : sf::Color(255, 140, 95));
    panel.setOutlineThickness(3.0f);
    window.draw(panel);

    if (status_ == PlayStatus::Won)
    {
        game_.ui().drawCenteredText(window, "YOU WIN", 42, 230.0f, sf::Color(190, 240, 160));
        game_.ui().drawCenteredText(window, "Final score: " + formatSeconds(finalScore_), 24, 295.0f);
        game_.ui().drawCenteredText(window, savedBest_
            ? "New best score saved!"
            : "Best score unchanged", 20, 335.0f, sf::Color(205, 225, 230));
    }
    else
    {
        game_.ui().drawCenteredText(window, "YOU LOST", 42, 245.0f, sf::Color(255, 140, 95));
        game_.ui().drawCenteredText(window, "Too many failed attempts in a row", 22, 310.0f);
    }

    game_.ui().drawCenteredText(window, "Press Space/Enter to return to menu", 18, 385.f, sf::Color(205, 224, 230));
}

bool GameplayState::isInteractionKey(sf::Keyboard::Key key) const
{
    return (key == sf::Keyboard::Key::E) || (key == sf::Keyboard::Key::Space);
}

char GameplayState::keyToChar(sf::Keyboard::Key key) const
{
    switch (key)
    {
    case sf::Keyboard::Key::W:
        return 'W';

    case sf::Keyboard::Key::A:
        return 'A';

    case sf::Keyboard::Key::S:
        return 'S';

    case sf::Keyboard::Key::D:
        return 'D';

    default:
        return '?';
    }
}

sf::Keyboard::Key GameplayState::randomReactionKey()
{
    const std::array<sf::Keyboard::Key, 4> keys
    {
        sf::Keyboard::Key::W,
        sf::Keyboard::Key::A,
        sf::Keyboard::Key::S,
        sf::Keyboard::Key::D
    };

    std::uniform_int_distribution<std::size_t> distribution(0, keys.size() - 1);
    return keys[distribution(rng_)];
}