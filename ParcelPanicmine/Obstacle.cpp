// ============================================================
// Obstacle.cpp - Static road obstacles implementation
// Parcel Panic: The Midnight Journey
// ============================================================
#include "Obstacle.h"
#include "Constants.h"
#include <cmath>

Obstacle::Obstacle(sf::Vector2f position, ObstacleType type)
    : m_type(type)
    , m_coneShape()
    , m_barrierShape({38.f, 16.f})
    , m_barrierStripe({12.f, 16.f})
    , m_potholeShape(14.f)
    , m_coneStripe({14.f, 5.f})
{
    setupVisuals(position);
}

void Obstacle::setupVisuals(sf::Vector2f position) {
    switch (m_type) {
        case ObstacleType::Cone:
            m_coneShape.setPointCount(3);
            m_coneShape.setPoint(0, {14.f, 0.f});
            m_coneShape.setPoint(1, {0.f, 28.f});
            m_coneShape.setPoint(2, {28.f, 28.f});
            m_coneShape.setFillColor(sf::Color(245, 128, 28));
            m_coneShape.setOutlineColor(sf::Color(180, 78, 12));
            m_coneShape.setOutlineThickness(1.5f);
            m_coneShape.setPosition(position);

            m_coneStripe.setFillColor(sf::Color(245, 245, 250));
            m_coneStripe.setPosition({position.x + 7.f, position.y + 12.f});
            break;

        case ObstacleType::Barrier:
            m_barrierShape.setFillColor(sf::Color(200, 56, 48));
            m_barrierShape.setOutlineColor(sf::Color(238, 238, 245));
            m_barrierShape.setOutlineThickness(2.f);
            m_barrierShape.setPosition(position);

            m_barrierStripe.setFillColor(sf::Color(238, 238, 245));
            m_barrierStripe.setPosition({position.x + 13.f, position.y});
            break;

        case ObstacleType::Pothole:
            m_potholeShape.setFillColor(sf::Color(24, 24, 38));
            m_potholeShape.setOutlineColor(sf::Color(62, 66, 92));
            m_potholeShape.setOutlineThickness(2.f);
            m_potholeShape.setPosition(position);
            break;
    }
}

void Obstacle::draw(sf::RenderTarget& target) const {
    switch (m_type) {
        case ObstacleType::Cone:
            target.draw(m_coneShape);
            target.draw(m_coneStripe);
            break;
        case ObstacleType::Barrier:
            target.draw(m_barrierShape);
            target.draw(m_barrierStripe);
            break;
        case ObstacleType::Pothole:
            target.draw(m_potholeShape);
            break;
    }
}

sf::FloatRect Obstacle::getBounds() const {
    switch (m_type) {
        case ObstacleType::Cone:    return m_coneShape.getGlobalBounds();
        case ObstacleType::Barrier: return m_barrierShape.getGlobalBounds();
        case ObstacleType::Pothole: return m_potholeShape.getGlobalBounds();
    }
    return {};
}

sf::Vector2f Obstacle::getPosition() const {
    switch (m_type) {
        case ObstacleType::Cone:    return m_coneShape.getPosition();
        case ObstacleType::Barrier: return m_barrierShape.getPosition();
        case ObstacleType::Pothole: return m_potholeShape.getPosition();
    }
    return {};
}

// ---- Obstacle Manager ----

ObstacleManager::ObstacleManager()
    : m_rng(std::random_device{}())
{
}

void ObstacleManager::generateForLevel(int level) {
    m_obstacles.clear();

    const int numObstacles = 2 + level * 2;

    std::uniform_real_distribution<float> xDist(70.f, static_cast<float>(Constants::WINDOW_WIDTH) - 110.f);
    std::uniform_real_distribution<float> yDist(Constants::ROAD_Y_TOP + 24.f,
                                                 Constants::ROAD_Y_BOTTOM - 48.f);
    std::uniform_int_distribution<int> typeDist(0, 2);

    const sf::Vector2f playerSpawn(Constants::WINDOW_WIDTH / 2.f,
                                   Constants::ROAD_Y_BOTTOM - Constants::PLAYER_HEIGHT - 16.f);

    int placed = 0;
    int guard = 0;
    while (placed < numObstacles && guard < 100) {
        ++guard;
        const sf::Vector2f pos(xDist(m_rng), yDist(m_rng));

        // Keep player starting area safe
        if (std::hypot(pos.x - playerSpawn.x, pos.y - playerSpawn.y) < 110.f) {
            continue;
        }

        // Avoid stacking obstacles directly on top of one another
        bool tooClose = false;
        for (const auto& existing : m_obstacles) {
            const sf::Vector2f ep = existing.getPosition();
            if (std::hypot(pos.x - ep.x, pos.y - ep.y) < 60.f) {
                tooClose = true;
                break;
            }
        }
        if (tooClose) continue;

        const auto type = static_cast<ObstacleType>(typeDist(m_rng));
        m_obstacles.emplace_back(pos, type);
        ++placed;
    }
}

void ObstacleManager::draw(sf::RenderTarget& target) const {
    for (const auto& obs : m_obstacles) {
        obs.draw(target);
    }
}

std::vector<sf::FloatRect> ObstacleManager::getAllBounds() const {
    std::vector<sf::FloatRect> bounds;
    bounds.reserve(m_obstacles.size());
    for (const auto& obs : m_obstacles) {
        bounds.push_back(obs.getBounds());
    }
    return bounds;
}

void ObstacleManager::reset() {
    m_obstacles.clear();
}
