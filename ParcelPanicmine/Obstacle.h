// ============================================================
// Obstacle.h - Static road obstacles (cones, barriers, potholes)
// Parcel Panic: The Midnight Journey
// ============================================================
#pragma once

#include <SFML/Graphics.hpp>
#include <random>
#include <vector>

enum class ObstacleType {
    Cone,
    Barrier,
    Pothole
};

class Obstacle {
public:
    Obstacle(sf::Vector2f position, ObstacleType type);

    void draw(sf::RenderTarget& target) const;
    sf::FloatRect getBounds() const;
    sf::Vector2f  getPosition() const;

private:
    ObstacleType m_type;
    sf::ConvexShape    m_coneShape;
    sf::RectangleShape m_barrierShape;
    sf::RectangleShape m_barrierStripe;
    sf::CircleShape    m_potholeShape;
    sf::RectangleShape m_coneStripe;

    void setupVisuals(sf::Vector2f position);
};

// Manages static road obstacles per level
class ObstacleManager {
public:
    ObstacleManager();

    // Generate non-overlapping obstacles avoiding the player's starting spot
    void generateForLevel(int level);

    void draw(sf::RenderTarget& target) const;
    std::vector<sf::FloatRect> getAllBounds() const;
    void reset();

private:
    std::vector<Obstacle> m_obstacles;
    std::mt19937 m_rng;
};
