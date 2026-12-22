// ============================================================
// Traffic.h - Traffic manager: spawns and manages all vehicles
// Parcel Panic: The Midnight Journey
// ============================================================
#pragma once

#include <SFML/Graphics.hpp>
#include <array>
#include <random>
#include <vector>
#include "Vehicle.h"

class Traffic {
public:
    Traffic();

    // Update all vehicles and spawn new traffic based on level
    void update(float dt, int currentLevel);

    // Draw all active vehicles
    void draw(sf::RenderTarget& target) const;

    // Get all vehicle bounding boxes for collision detection
    std::vector<sf::FloatRect> getAllBounds() const;

    // Clear all active vehicles
    void reset();

    // Seed initial traffic (used for level start / demo scenes)
    void spawnInitialTraffic(int currentLevel);

private:
    // Textures owned stably here so std::vector<Vehicle> moves stay safe
    std::array<sf::Texture, 4> m_textures;
    std::array<bool, 4>        m_hasTexture;

    std::vector<Vehicle> m_vehicles;
    float m_spawnTimer;
    float m_spawnInterval;

    std::mt19937 m_rng;
    std::uniform_real_distribution<float> m_speedDist;
    std::uniform_int_distribution<int>    m_laneDist;
    std::uniform_int_distribution<int>    m_typeDist;

    void spawnVehicle(int currentLevel, float customX = -10000.f);
    float getLaneY(int lane) const;
    bool isLaneSpawnClear(int lane, float startX) const;
};
