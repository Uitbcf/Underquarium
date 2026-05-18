#include "Settings.hpp"

void Settings::setDifficulty(Difficulty difficulty)
{
    difficulty_ = difficulty;
}

void Settings::nextDifficulty()
{
    switch (difficulty_)
    {
    case Difficulty::Easy:
        difficulty_ = Difficulty::Medium;
        break;

    case Difficulty::Medium:
        difficulty_ = Difficulty::Hard;
        break;

    case Difficulty::Hard:
        difficulty_ = Difficulty::Easy;
        break;

    default:
        difficulty_ = Difficulty::Medium;
        break;
    }
}

void Settings::toggleSound()
{
    soundEnabled_ = !soundEnabled_;
}

Difficulty Settings::difficulty() const
{
    return difficulty_;
}

bool Settings::soundEnabled() const
{
    return soundEnabled_;
}

float Settings::reactionTimeLimit() const
{
    switch (difficulty_)
    {
    case Difficulty::Easy:
        return 2.2f;

    case Difficulty::Medium:
        return 1.5f;

    case Difficulty::Hard:
        return 1.0f;

    default:
        return 1.5f;
    }
}

float Settings::reactionCursorSpeed() const
{
    switch (difficulty_)
    {
    case Difficulty::Easy:
        return 0.75f;

    case Difficulty::Medium:
        return 1.0f;

    case Difficulty::Hard:
        return 1.35f;

    default:
        return 1.0f;
    }
}

int Settings::failLimit() const
{
    switch (difficulty_)
    {
    case Difficulty::Easy:
        return 4;

    case Difficulty::Medium:
        return 3;

    case Difficulty::Hard:
        return 2;

    default:
        return 3;
    }
}

float Settings::scoreMultiplier() const
{
    switch (difficulty_)
    {
    case Difficulty::Easy:
        return 1.25f;

    case Difficulty::Medium:
        return 1.0f;

    case Difficulty::Hard:
        return 0.75f;

    default:
        return 1.0f;
    }
}

std::string Settings::difficultyName() const
{
    switch (difficulty_)
    {
    case Difficulty::Easy:
        return "Easy";

    case Difficulty::Medium:
        return "Medium";

    case Difficulty::Hard:
        return "Hard";

    default:
        return "Medium";
    }
}