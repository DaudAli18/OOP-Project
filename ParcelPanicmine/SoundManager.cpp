// ============================================================
// SoundManager.cpp - WAV audio loader with procedural SFML 3.1 fallback
// Parcel Panic: The Midnight Journey
//
// SFML 3.1 Notes:
//   - sf::Uint8 / sf::Int16 removed -> using std::uint8_t / std::int16_t
//   - sf::SoundBuffer::loadFromSamples requires a channelMap vector
//   - sf::Sound has no default constructor; constructed with a buffer
// ============================================================
#include "SoundManager.h"
#include <cmath>
#include <cstdint>
#include <filesystem>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

SoundManager::SoundManager()
    : m_pickupBuffer(loadOrFallback(
          "sounds/pickup.wav",
          generateMelody({{880.f, 0.08f}, {1100.f, 0.08f}, {1320.f, 0.12f}}, 0.35f)))
    , m_crashBuffer(loadOrFallback(
          "sounds/crash.wav",
          generateNoise(0.30f, 0.50f)))
    , m_deliveryBuffer(loadOrFallback(
          "sounds/delivery.wav",
          generateMelody({{523.f, 0.10f}, {659.f, 0.10f}, {784.f, 0.10f}, {1047.f, 0.20f}}, 0.35f)))
    , m_winBuffer(loadOrFallback(
          "sounds/win.wav",
          generateMelody({{523.f, 0.15f}, {659.f, 0.15f}, {784.f, 0.15f},
                          {1047.f, 0.15f}, {1319.f, 0.30f}}, 0.40f)))
    , m_loseBuffer(loadOrFallback(
          "sounds/lose.wav",
          generateMelody({{400.f, 0.20f}, {350.f, 0.20f}, {300.f, 0.20f}, {250.f, 0.40f}}, 0.40f)))
    , m_tickBuffer(loadOrFallback(
          "sounds/tick.wav",
          generateTone(1000.f, 0.05f, 0.25f, true)))
    , m_pickupSound(m_pickupBuffer)
    , m_crashSound(m_crashBuffer)
    , m_deliverySound(m_deliveryBuffer)
    , m_winSound(m_winBuffer)
    , m_loseSound(m_loseBuffer)
    , m_tickSound(m_tickBuffer)
    , m_muted(false)
{
}

void SoundManager::playPickup()   { if (!m_muted) m_pickupSound.play(); }
void SoundManager::playCrash()    { if (!m_muted) m_crashSound.play(); }
void SoundManager::playDelivery() { if (!m_muted) m_deliverySound.play(); }
void SoundManager::playWin()      { if (!m_muted) m_winSound.play(); }
void SoundManager::playLose()     { if (!m_muted) m_loseSound.play(); }
void SoundManager::playTick()     { if (!m_muted) m_tickSound.play(); }

void SoundManager::toggleMute() { m_muted = !m_muted; }
bool SoundManager::isMuted() const { return m_muted; }

sf::SoundBuffer SoundManager::loadOrFallback(const std::string& path, sf::SoundBuffer fallback) {
    sf::SoundBuffer buffer;
    if (std::filesystem::exists(path) && buffer.loadFromFile(path)) {
        return buffer;
    }
    return fallback;
}

sf::SoundBuffer SoundManager::generateTone(float frequency, float duration,
                                           float volume, bool decay) {
    const unsigned int sampleRate = 44100;
    const auto sampleCount = static_cast<std::uint64_t>(sampleRate * duration);
    std::vector<std::int16_t> samples(sampleCount);

    for (std::uint64_t i = 0; i < sampleCount; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(sampleRate);
        const float envelope = decay ? (1.0f - t / duration) : 1.0f;
        const float sample = std::sin(2.0f * static_cast<float>(M_PI) * frequency * t);
        samples[i] = static_cast<std::int16_t>(sample * envelope * volume * 32767.f);
    }

    const std::vector<sf::SoundChannel> channelMap = { sf::SoundChannel::Mono };
    sf::SoundBuffer buffer;
    if (!buffer.loadFromSamples(samples.data(), sampleCount, 1, sampleRate, channelMap)) {
        return sf::SoundBuffer{};
    }
    return buffer;
}

sf::SoundBuffer SoundManager::generateNoise(float duration, float volume) {
    const unsigned int sampleRate = 44100;
    const auto sampleCount = static_cast<std::uint64_t>(sampleRate * duration);
    std::vector<std::int16_t> samples(sampleCount);

    unsigned int seed = 12345;
    for (std::uint64_t i = 0; i < sampleCount; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(sampleRate);
        const float envelope = 1.0f - t / duration;

        seed = seed * 1103515245u + 12345u;
        const float noise = static_cast<float>(static_cast<int>(seed >> 16) % 1000) / 500.f - 1.0f;
        const float rumble = std::sin(2.0f * static_cast<float>(M_PI) * 80.f * t);
        const float mixed = noise * 0.7f + rumble * 0.3f;

        samples[i] = static_cast<std::int16_t>(mixed * envelope * volume * 32767.f);
    }

    const std::vector<sf::SoundChannel> channelMap = { sf::SoundChannel::Mono };
    sf::SoundBuffer buffer;
    if (!buffer.loadFromSamples(samples.data(), sampleCount, 1, sampleRate, channelMap)) {
        return sf::SoundBuffer{};
    }
    return buffer;
}

sf::SoundBuffer SoundManager::generateMelody(const std::vector<std::pair<float, float>>& notes,
                                             float volume) {
    const unsigned int sampleRate = 44100;

    std::uint64_t totalSamples = 0;
    for (const auto& note : notes) {
        totalSamples += static_cast<std::uint64_t>(sampleRate * note.second);
    }

    std::vector<std::int16_t> samples(totalSamples);
    std::uint64_t offset = 0;

    for (const auto& note : notes) {
        const auto noteSamples = static_cast<std::uint64_t>(sampleRate * note.second);
        for (std::uint64_t i = 0; i < noteSamples; ++i) {
            const float t = static_cast<float>(i) / static_cast<float>(sampleRate);
            float envelope = 1.0f - t / note.second;
            envelope = envelope * envelope;

            const float sample = std::sin(2.0f * static_cast<float>(M_PI) * note.first * t) * 0.7f
                               + std::sin(4.0f * static_cast<float>(M_PI) * note.first * t) * 0.2f
                               + std::sin(6.0f * static_cast<float>(M_PI) * note.first * t) * 0.1f;

            samples[offset + i] = static_cast<std::int16_t>(sample * envelope * volume * 32767.f);
        }
        offset += noteSamples;
    }

    const std::vector<sf::SoundChannel> channelMap = { sf::SoundChannel::Mono };
    sf::SoundBuffer buffer;
    if (!buffer.loadFromSamples(samples.data(), totalSamples, 1, sampleRate, channelMap)) {
        return sf::SoundBuffer{};
    }
    return buffer;
}
