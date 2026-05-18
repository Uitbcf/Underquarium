#pragma once

#include <optional>
#include <string>

class ScoreManager
{
public:
    explicit ScoreManager(std::string filePath);

    std::optional<float> bestScore() const;
    bool saveIfBest(float score);
    std::string formattedBestScore() const;

private:
    std::string filePath_;
    std::optional<float> bestScore_;

    void load();
    void save() const;
};