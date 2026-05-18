#pragma once

#include <SFML/Audio.hpp>
#include <array>
#include <optional>

class Audio
{
public:
    Audio();

    void playSuccess(bool enabled);
    void playFailure(bool enabled);
    void playDelivery(bool enabled);

private:
    enum Tone
    {
        Success,
        Failure,
        Delivery,
        Count
    };

    void play(Tone tone, bool enabled);
    sf::SoundBuffer makeTone(float frequency, float durationSeconds, float volume) const;

    std::array<sf::SoundBuffer, Count> buffers_;
    std::optional<sf::Sound> sound_;
};