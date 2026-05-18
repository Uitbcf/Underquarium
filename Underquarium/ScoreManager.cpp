#include "ScoreManager.hpp"
#include <fstream>
#include <iomanip>
#include <sstream>

ScoreManager::ScoreManager(std::string filePath)
    : filePath_(std::move(filePath))
{
    load();
}

std::optional<float> ScoreManager::bestScore() const
{
    return bestScore_;
}

bool ScoreManager::saveIfBest(float score)
{
    if ((!bestScore_.has_value()) || (score < bestScore_.value()))
    {
        bestScore_ = score;
        save();
        return true;
    }

    return false;
}

std::string ScoreManager::formattedBestScore() const
{
    if (!bestScore_.has_value())
    {
        return "No completed game yet";
    }

    std::ostringstream output;
    output << std::fixed << std::setprecision(2) << bestScore_.value() << " seconds";
    return output.str();
}

void ScoreManager::load()
{
    std::ifstream input(filePath_);

    float score = 0.0f;

    if ((input >> score) && (score > 0.0f))
    {
        bestScore_ = score;
    }
}

void ScoreManager::save() const
{
    std::ofstream output(filePath_, std::ios::trunc);

    if (bestScore_)
    {
        output << std::fixed << std::setprecision(2) << bestScore_.value();
    }
}