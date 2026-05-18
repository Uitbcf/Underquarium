#pragma once

#include <string>

enum class Difficulty
{
    Easy,
    Medium,
    Hard
};

class Settings
{
public:
    void setDifficulty(Difficulty difficulty);
    void nextDifficulty();
    void toggleSound();

    Difficulty difficulty() const;
    bool soundEnabled() const;

    float reactionTimeLimit() const;
    float reactionCursorSpeed() const;
    int failLimit() const;
    float scoreMultiplier() const;
    std::string difficultyName() const;

private:
    Difficulty difficulty_ { Difficulty::Medium };
    bool soundEnabled_ { true };
};
