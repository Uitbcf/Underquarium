#include "Timer.hpp"

void Timer::start()
{
    if (!running_)
    {
        clock_.restart();
        running_ = true;
    }
}

void Timer::stop()
{
    if (running_)
    {
        storedSeconds_ += clock_.getElapsedTime().asSeconds();
        running_ = false;
    }
}

void Timer::reset()
{
    storedSeconds_ = 0.0f;
    clock_.restart();
    running_ = false;
}

float Timer::elapsedSeconds() const
{
    if (running_)
    {
        return (storedSeconds_ + clock_.getElapsedTime().asSeconds());
    }

    return storedSeconds_;
}

bool Timer::running() const
{
    return running_;
}