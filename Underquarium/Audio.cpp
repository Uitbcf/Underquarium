#include "Audio.hpp"
#include <cmath>
#include <cstdint>
#include <vector>

Audio::Audio()
{
    buffers_[Success] = makeTone(2700.f, 0.1f, 2800.0f);
    buffers_[Failure] = makeTone(180.f, 0.2f, 3200.0f);
    buffers_[Delivery] = makeTone(700.f, 0.12f, 3000.0f);
}

void Audio::playSuccess(bool enabled)
{
    play(Success, enabled);
}

void Audio::playFailure(bool enabled)
{
    play(Failure, enabled);
}

void Audio::playDelivery(bool enabled)
{
    play(Delivery, enabled);
}

void Audio::play(Tone tone, bool enabled)
{
    if (!enabled)
    {
        return;
    }

    sound_.emplace(buffers_[tone]);
    sound_->play();
}

sf::SoundBuffer Audio::makeTone(float frequency, float durationSeconds, float volume) const
{
    constexpr unsigned sampleRate = 44100;
    constexpr float pi = 3.141592f;
    const std::vector<sf::SoundChannel> channelMap{ sf::SoundChannel::Mono };
    const std::size_t sampleCount = static_cast<std::size_t>(sampleRate * durationSeconds);
    std::vector<std::int16_t> samples(sampleCount);

    for (std::size_t index = 0; index < samples.size(); ++index)
    {
        const float time = static_cast<float>(index) / static_cast<float>(sampleRate);
        const float fade = 1.0f - static_cast<float>(index) / static_cast<float>(sampleCount);
        samples[index] = static_cast<std::int16_t>(std::sin(2.0f * pi * frequency * time) * volume * fade);
    }

    sf::SoundBuffer buffer;

    if (!buffer.loadFromSamples(samples.data(), samples.size(), channelMap.size(), sampleRate, channelMap))
    {
        return {};
    }

    return buffer;
}