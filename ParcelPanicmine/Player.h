// ============================================================
// Player.h - Player (Delivery Scooter Rider) class declaration
// Parcel Panic: The Midnight Journey
// ============================================================
#pragma once

#include <SFML/Graphics.hpp>
#include <optional>
#include <vector>
#include "Constants.h"

class Player {
public:
    Player();

    // Handle keyboard input (WASD / Arrow keys) for movement
    void handleInput(float dt);

    // Update player state (invincibility timer, exhaust puffs)
    void update(float dt);

    // Draw the rider onto any SFML RenderTarget
    void draw(sf::RenderTarget& target) const;

    // Reset player to starting state and position
    void reset();

    // Bounding box for collision detection
    sf::FloatRect getBounds() const;
    sf::Vector2f  getCenter() const;

    // Get/set position
    sf::Vector2f getPosition() const;
    void setPosition(sf::Vector2f pos);

    // Lives management
    int  getLives() const;
    void loseLife();
    bool isAlive() const;

    // Invincibility after being hit
    bool isInvincible() const;
    void setInvincible();

    // Parcel carrying state
    bool hasParcel() const;
    void pickUpParcel();
    void deliverParcel();

private:
    // Optional sprite textures (declared BEFORE sprites so textures outlive sprites)
    sf::Texture m_texture;
    std::optional<sf::Sprite> m_sprite;
    bool m_useTexture;

    sf::Texture m_parcelTexture;
    std::optional<sf::Sprite> m_parcelSprite;
    bool m_useParcelTexture;

    // Procedural bike/rider fallback shapes (and hitbox anchor)
    sf::RectangleShape m_body;         // Anchor / scooter chassis
    sf::RectangleShape m_seat;         // Rider seat
    sf::CircleShape    m_wheelFront;   // Front wheel
    sf::CircleShape    m_wheelBack;    // Back wheel
    sf::RectangleShape m_parcelBox;    // Procedural parcel on rear rack
    sf::CircleShape    m_riderHead;    // Rider helmet
    sf::RectangleShape m_riderBody;    // Rider jacket

    // Small exhaust smoke puffs behind scooter while moving
    struct ExhaustPuff {
        sf::Vector2f pos;
        float life;
        float maxLife;
        float radius;
    };
    std::vector<ExhaustPuff> m_puffs;
    float m_puffTimer;

    int   m_lives;
    bool  m_invincible;
    float m_invincibleTimer;
    bool  m_carryingParcel;
    float m_blinkTimer;
    bool  m_visible;
    bool  m_facingRight;
    bool  m_isMoving;

    void updateVisualPositions();
};
