// ============================================================
// HUD.h - Heads-Up Display (deliveries, score, timer, lives, mini-radar)
// Parcel Panic: The Midnight Journey
// ============================================================
#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

class HUD {
public:
    explicit HUD(const sf::Font& font);

    // Update all HUD values and mini-radar dots
    void update(int score, int bestScore, int lives, float timeLeft,
                int deliveries, int totalDeliveries, int level, bool hasParcel,
                sf::Vector2f playerCenter = {512.f, 400.f},
                sf::Vector2f targetCenter = {512.f, 400.f},
                bool hasTarget = false);

    // Draw the HUD onto any SFML RenderTarget
    void draw(sf::RenderTarget& target) const;

private:
    // Text elements
    sf::Text m_deliveryText;
    sf::Text m_scoreText;
    sf::Text m_bestText;
    sf::Text m_timerText;
    sf::Text m_levelText;
    sf::Text m_parcelIndicator;

    // HUD panels (matching midnight rounded card style)
    sf::RectangleShape m_leftPanel;
    sf::RectangleShape m_centerPanel;
    sf::RectangleShape m_rightPanel;

    // Icons
    sf::RectangleShape m_parcelIcon;
    sf::RectangleShape m_parcelIconRibbon;
    sf::CircleShape    m_coinIcon;
    sf::CircleShape    m_clockIcon;
    sf::RectangleShape m_clockHand;
    sf::RectangleShape m_clockHandStatic;

    // Lives indicators
    std::vector<sf::CircleShape> m_hearts;

    // Bottom-left mini-radar
    sf::CircleShape m_radarBg;
    std::vector<sf::RectangleShape> m_radarGrid;
    sf::CircleShape m_radarPlayerDot;
    sf::CircleShape m_radarTargetDot;
    bool m_hasTarget;
};
