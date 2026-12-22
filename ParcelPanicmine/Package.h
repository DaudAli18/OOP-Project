// ============================================================
// Package.h - Parcel pickup, delivery zones, and directional guide arrows
// Parcel Panic: The Midnight Journey
// ============================================================
#pragma once

#include <SFML/Graphics.hpp>
#include <optional>
#include <random>
#include <vector>

class Package {
public:
    Package();

    // Spawn a new parcel pickup point on the road
    void spawnPickup();

    // Spawn a reachable delivery zone on the top or bottom sidewalk curb
    void spawnDeliveryZone();

    // Update bobbing, glowing pulse, and directional chevron animation
    void update(float dt, sf::Vector2f playerCenter = {0.f, 0.f});

    // Draw parcel, delivery zone, and green guide arrows
    void draw(sf::RenderTarget& target) const;

    // Collision / trigger checks
    bool checkPickup(sf::FloatRect playerBounds) const;
    bool checkDelivery(sf::FloatRect playerBounds) const;

    // State accessors
    bool isPickupActive() const;
    bool isDeliveryActive() const;
    void setPickupActive(bool active);
    void setDeliveryActive(bool active);

    // Target position for HUD radar / guide arrows
    bool hasActiveTarget() const;
    sf::Vector2f getTargetPosition() const;

    void reset();

private:
    // Optional parcel sprite texture (assets/parcel.png)
    sf::Texture m_parcelTexture;
    std::optional<sf::Sprite> m_parcelSprite;
    bool m_useTexture;

    // Pickup parcel visuals & hitbox
    sf::RectangleShape m_parcelBox;
    sf::RectangleShape m_parcelRibbon;
    sf::RectangleShape m_parcelRibbonV;
    sf::CircleShape    m_pickupGlow;
    sf::Vector2f       m_pickupBasePos;
    bool m_pickupActive;

    // Delivery zone visuals
    sf::RectangleShape m_deliveryZone;
    sf::ConvexShape    m_deliveryArrow;
    bool m_deliveryActive;

    // Animated green guide chevrons pointing toward active target
    std::vector<sf::ConvexShape> m_guideChevrons;
    sf::Vector2f m_playerCenter;

    float m_bobTimer;
    float m_glowTimer;

    std::mt19937 m_rng;

    void updateGuideChevrons();
};
