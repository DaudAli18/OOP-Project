// ============================================================
// Road.h - Midnight city background, sidewalks, crosswalks, and scrolling lanes
// Parcel Panic: The Midnight Journey
// ============================================================
#pragma once

#include <SFML/Graphics.hpp>
#include <optional>
#include <vector>
#include "Constants.h"

class Road {
public:
    Road();

    // Update scrolling lane dashes and pulsing streetlamp glows
    void update(float dt, float scrollSpeed);

    // Draw background scene onto any SFML RenderTarget (window or texture)
    void draw(sf::RenderTarget& target) const;

private:
    // Optional pre-rendered city background texture (assets/city_background.png)
    sf::Texture m_bgTexture;
    std::optional<sf::Sprite> m_bgSprite;
    bool m_useTexture;

    // Procedural fallback background layers
    sf::RectangleShape m_sky;
    struct Building {
        sf::RectangleShape body;
        std::vector<sf::RectangleShape> windows;
        sf::RectangleShape roof;
    };
    std::vector<Building> m_buildings;

    sf::RectangleShape m_sidewalkTop;
    sf::RectangleShape m_sidewalkBottom;
    sf::RectangleShape m_roadSurface;

    // Animated lane dividers (drawn in both texture and procedural modes)
    struct LaneLine {
        std::vector<sf::RectangleShape> dashes;
    };
    std::vector<LaneLine> m_laneLines;

    struct Tree {
        sf::RectangleShape trunk;
        sf::CircleShape    canopy;
    };
    std::vector<Tree> m_trees;

    struct Lamp {
        sf::RectangleShape pole;
        sf::CircleShape    light;
        sf::CircleShape    glow;
    };
    std::vector<Lamp> m_lamps;

    std::vector<sf::CircleShape> m_stars;
    sf::CircleShape m_moon;

    // Subtle animated streetlight halos layered on top of city_background.png
    std::vector<sf::CircleShape> m_ambientHalos;
    float m_pulseTimer;

    void setupScene();
    void setupLaneLines();
    void setupBuildings();
    void setupTrees();
    void setupLamps();
    void setupStars();
};
