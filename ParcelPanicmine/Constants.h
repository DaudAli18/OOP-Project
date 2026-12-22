// ============================================================
// Constants.h - Game-wide constants and configuration
// Parcel Panic: The Midnight Journey
// Built with SFML 3.1
// ============================================================
#pragma once

namespace Constants {
    // Window dimensions
    constexpr unsigned int WINDOW_WIDTH  = 1024;
    constexpr unsigned int WINDOW_HEIGHT = 768;
    constexpr const char* WINDOW_TITLE   = "Parcel Panic: The Midnight Journey";

    // Player settings
    constexpr float PLAYER_SPEED       = 300.f;
    constexpr float PLAYER_WIDTH       = 56.f;
    constexpr float PLAYER_HEIGHT      = 42.f;
    constexpr int   PLAYER_MAX_LIVES   = 3;
    constexpr float INVINCIBLE_TIME    = 2.0f;  // seconds of invincibility after hit

    // Traffic / Vehicle settings
    constexpr float VEHICLE_MIN_SPEED  = 140.f;
    constexpr float VEHICLE_MAX_SPEED  = 340.f;
    constexpr float VEHICLE_WIDTH      = 72.f;
    constexpr float VEHICLE_HEIGHT     = 38.f;
    constexpr float SPAWN_INTERVAL     = 1.25f; // seconds between spawns (initial)
    constexpr float MIN_SPAWN_INTERVAL = 0.40f; // fastest spawn rate

    // Road settings
    constexpr float ROAD_Y_TOP         = 200.f; // top edge of the main road
    constexpr float ROAD_Y_BOTTOM      = 600.f; // bottom edge of the main road
    constexpr int   NUM_LANES          = 4;
    constexpr float LANE_HEIGHT        = 100.f;
    constexpr float SIDEWALK_HEIGHT    = 60.f;

    // Parcel / Package settings
    constexpr float PARCEL_SIZE        = 34.f;
    constexpr int   PARCELS_PER_LEVEL  = 5;
    constexpr int   PICKUP_SCORE       = 50;
    constexpr int   PARCEL_SCORE       = 150;
    constexpr float DELIVERY_ZONE_W    = 88.f;
    constexpr float DELIVERY_ZONE_H    = 52.f;

    // Game settings
    constexpr float LEVEL_TIME         = 120.f; // seconds per level
    constexpr int   MAX_LEVELS         = 5;
    constexpr float SPEED_INCREASE     = 0.15f; // speed multiplier increase per level

    // Obstacle settings
    constexpr float OBSTACLE_SIZE      = 26.f;

    // Asset and persistence paths
    constexpr const char* HIGH_SCORE_FILE = "scores.txt";
    constexpr const char* FONT_PATH       = "assets/font.ttf";
}
