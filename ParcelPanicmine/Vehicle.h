// ============================================================
// Vehicle.h - Single traffic vehicle class
// Parcel Panic: The Midnight Journey
// ============================================================
#pragma once

#include <SFML/Graphics.hpp>
#include <optional>

// Different vehicle types for visual variety
enum class VehicleType {
    Car,
    Taxi,
    Truck,
    BlueCar
};

class Vehicle {
public:
    // Construct a vehicle at position, moving in direction (-1 = left, +1 = right).
    // Optional non-owning texture pointer (owned by Traffic) avoids dangling pointers on vector resize.
    Vehicle(sf::Vector2f position, float speed, float direction,
            VehicleType type, const sf::Texture* texture = nullptr);

    void update(float dt);
    void draw(sf::RenderTarget& target) const;

    sf::FloatRect getBounds() const;
    bool isOffScreen() const;
    sf::Vector2f getPosition() const;
    float getDirection() const;

private:
    // Optional textured sprite (non-owning pointer to Traffic's texture array)
    std::optional<sf::Sprite> m_sprite;
    sf::ConvexShape m_headlightBeam;

    // Procedural fallback shapes (also anchors hitbox bounds)
    sf::RectangleShape m_body;
    sf::RectangleShape m_roof;
    sf::CircleShape    m_wheelF;
    sf::CircleShape    m_wheelR;
    sf::RectangleShape m_headlight;

    float m_speed;
    float m_direction;   // -1.f or 1.f
    VehicleType m_type;
    float m_width;
    float m_height;

    void setupVisuals(const sf::Texture* texture);
    void updateVisualPositions();
};
