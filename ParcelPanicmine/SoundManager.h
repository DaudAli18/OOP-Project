// ============================================================
// SoundManager.h - Manages all game sound effects
// Loads .wav files from sounds/ and falls back to procedural
// SFML synthesis if external audio files are missing.
// Parcel Panic: The Midnight Journey
// ============================================================
#pragma once

#include <SFML/Audio.hpp>
#include <string>
#include <utility>
#include <vector>

class SoundManager {
public:
    SoundManager();

    void playPickup();
    void playCrash();
    void playDelivery();
    void playWin();
    void playLose();
    void playTick();

    // Audio mute toggle
    void toggleMute();
    bool isMuted() const;

private:
    // Sound buffers must outlive sf::Sound instances
    sf::SoundBuffer m_pickupBuffer;
    sf::SoundBuffer m_crashBuffer;
    sf::SoundBuffer m_deliveryBuffer;
    sf::SoundBuffer m_winBuffer;
    sf::SoundBuffer m_loseBuffer;
    sf::SoundBuffer m_tickBuffer;

    // Active sound instances (SFML 3: constructed with buffer reference)
    sf::Sound m_pickupSound;
    sf::Sound m_crashSound;
    sf::Sound m_deliverySound;
    sf::Sound m_winSound;
    sf::Sound m_loseSound;
    sf::Sound m_tickSound;

    bool m_muted;

    // Load a WAV file if present, otherwise use procedural fallback buffer
    static sf::SoundBuffer loadOrFallback(const std::string& path, sf::SoundBuffer fallback);

    // Procedural sound waveform generators
    static sf::SoundBuffer generateTone(float frequency, float duration,
                                        float volume = 0.5f, bool decay = true);
    static sf::SoundBuffer generateNoise(float duration, float volume = 0.5f);
    static sf::SoundBuffer generateMelody(const std::vector<std::pair<float, float>>& notes,
                                          float volume = 0.5f);
};
