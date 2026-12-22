// ============================================================
// Traffic.cpp - Traffic manager implementation
// Parcel Panic: The Midnight Journey
// ============================================================
#include "Traffic.h"
#include "Constants.h"
#include <cmath>
#include <filesystem>
using namespace std;

Traffic::Traffic()
    : m_hasTexture{false, false, false, false}
    , m_spawnTimer(0.f)
    , m_spawnInterval(Constants::SPAWN_INTERVAL)
    , m_rng(random_device{}())
    , m_speedDist(Constants::VEHICLE_MIN_SPEED, Constants::VEHICLE_MAX_SPEED)
    , m_laneDist(0, Constants::NUM_LANES - 1)
    , m_typeDist(0, 3)
{
    // One image for each vehicle type
    const array<const char*, 4> texturePaths = {
        "assets/traffic_car.png",
        "assets/traffic_taxi.png",
        "assets/traffic_truck.png",
        "assets/traffic_blue_car.png"
    };

    for (size_t i = 0; i < texturePaths.size(); ++i) {
        if (filesystem::exists(texturePaths[i]) &&
            m_textures[i].loadFromFile(texturePaths[i])) {
            m_textures[i].setSmooth(false);
            m_hasTexture[i] = true;
        }
    }
}

void Traffic::update(float dt, int currentLevel) {
    // Higher level = shorter gap between vehicles
    m_spawnInterval = Constants::SPAWN_INTERVAL - (currentLevel - 1) * 0.16f;
    if (m_spawnInterval < Constants::MIN_SPAWN_INTERVAL) {
        m_spawnInterval = Constants::MIN_SPAWN_INTERVAL;
    }

    m_spawnTimer += dt;
    if (m_spawnTimer >= m_spawnInterval) {
        spawnVehicle(currentLevel);
        m_spawnTimer = 0.f;
    }

    for (auto& vehicle : m_vehicles) {
        vehicle.update(dt);
    }

    // Remove vehicles that have left the screen
    for (size_t i = 0; i < m_vehicles.size(); ) {
        if (m_vehicles[i].isOffScreen()) {
            m_vehicles.erase(m_vehicles.begin() + i);   // next vehicle shifts into index i
        } else {
            ++i;
        }
    }
}

void Traffic::draw(sf::RenderTarget& target) const {
    for (const auto& vehicle : m_vehicles) {
        vehicle.draw(target);
    }
}

vector<sf::FloatRect> Traffic::getAllBounds() const {
    vector<sf::FloatRect> bounds;
    bounds.reserve(m_vehicles.size());
    for (const auto& vehicle : m_vehicles) {
        bounds.push_back(vehicle.getBounds());
    }
    return bounds;
}

void Traffic::reset() {
    m_vehicles.clear();
    m_spawnTimer = 0.f;
    m_spawnInterval = Constants::SPAWN_INTERVAL;
}

void Traffic::spawnInitialTraffic(int currentLevel) {
    reset();

    // One starting vehicle in each lane
    const array<float, 4> xs = {180.f, 760.f, 460.f, 240.f};
    for (int lane = 0; lane < Constants::NUM_LANES; ++lane) {
        const float direction = (lane % 2 == 0) ? 1.f : -1.f;   // lanes alternate
        const float speed = m_speedDist(m_rng) * (1.f + (currentLevel - 1) * Constants::SPEED_INCREASE);
        const int typeIdx = (lane + 3) % 4;
        const auto type = static_cast<VehicleType>(typeIdx);
        const sf::Texture* tex = m_hasTexture[typeIdx] ? &m_textures[typeIdx] : nullptr;

        m_vehicles.emplace_back(sf::Vector2f{xs[lane], getLaneY(lane)}, speed, direction, type, tex);
    }
}

void Traffic::spawnVehicle(int currentLevel, float customX) {
    // Start from a random lane and check each lane until a clear one is found
    int chosenLane = m_laneDist(m_rng);
    float startX = customX;

    for (int attempt = 0; attempt < Constants::NUM_LANES; ++attempt) {
        const int candidate = (chosenLane + attempt) % Constants::NUM_LANES;
        const float dir = (candidate % 2 == 0) ? 1.f : -1.f;

        // Spawn just off screen, unless a custom x was given
        float sx = customX;
        if (!(customX > -5000.f)) {
            sx = (dir > 0.f) ? -120.f : float(Constants::WINDOW_WIDTH) + 30.f;
        }

        if (isLaneSpawnClear(candidate, sx)) {
            chosenLane = candidate;
            startX = sx;
            break;
        }
        if (attempt == Constants::NUM_LANES - 1) {
            return;   // every lane is busy, so skip this spawn
        }
    }

    const float direction = (chosenLane % 2 == 0) ? 1.f : -1.f;
    const float speed = m_speedDist(m_rng) * (1.f + (currentLevel - 1) * Constants::SPEED_INCREASE);
    const int typeIdx = m_typeDist(m_rng);
    const auto type = static_cast<VehicleType>(typeIdx);
    const sf::Texture* tex = m_hasTexture[typeIdx] ? &m_textures[typeIdx] : nullptr;

    m_vehicles.emplace_back(sf::Vector2f{startX, getLaneY(chosenLane)}, speed, direction, type, tex);
}

float Traffic::getLaneY(int lane) const {
    return Constants::ROAD_Y_TOP + 26.f + lane * Constants::LANE_HEIGHT;
}

// A lane is clear if no vehicle in it is within 180 pixels of the start point
bool Traffic::isLaneSpawnClear(int lane, float startX) const {
    const float laneY = getLaneY(lane);
    for (const auto& v : m_vehicles) {
        const sf::Vector2f pos = v.getPosition();
        if (abs(pos.y - laneY) < 20.f && abs(pos.x - startX) < 180.f) {
            return false;
        }
    }
    return true;
}
