#pragma once

#include <SFML/System/Clock.hpp>
#include <SFML/System/Time.hpp>

class Timer
{
public:
    void start();
    void stop();
    void reset();
    float elapsedSeconds() const;
    bool running() const;

private:
    sf::Clock clock_;
    float storedSeconds_ { 0.0f };
    bool running_ { false };
};