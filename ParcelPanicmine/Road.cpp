// ============================================================
// Road.cpp - Midnight city backdrop, sidewalks, animated lane dashes
// Parcel Panic: The Midnight Journey
// ============================================================
#include "Road.h"
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <random>

Road::Road()
    : m_useTexture(false)
    , m_sky({static_cast<float>(Constants::WINDOW_WIDTH), Constants::ROAD_Y_TOP})
    , m_sidewalkTop({static_cast<float>(Constants::WINDOW_WIDTH), Constants::SIDEWALK_HEIGHT})
    , m_sidewalkBottom({static_cast<float>(Constants::WINDOW_WIDTH),
                        static_cast<float>(Constants::WINDOW_HEIGHT) - Constants::ROAD_Y_BOTTOM})
    , m_roadSurface({static_cast<float>(Constants::WINDOW_WIDTH),
                     Constants::ROAD_Y_BOTTOM - Constants::ROAD_Y_TOP})
    , m_moon(22.f)
    , m_pulseTimer(0.f)
{
    // Prefer pre-rendered pixel-art city scene if available
    if (std::filesystem::exists("assets/city_background.png") &&
        m_bgTexture.loadFromFile("assets/city_background.png")) {
        m_bgTexture.setSmooth(false);
        m_bgSprite.emplace(m_bgTexture);
        m_useTexture = true;
    }

    setupScene();
}

void Road::setupScene() {
    if (!m_useTexture) {
        m_sky.setPosition({0.f, 0.f});
        m_sky.setFillColor(sf::Color(15, 12, 42));

        m_moon.setFillColor(sf::Color(245, 240, 198));
        m_moon.setPosition({static_cast<float>(Constants::WINDOW_WIDTH) - 96.f, 18.f});

        setupStars();
        setupBuildings();

        m_sidewalkTop.setPosition({0.f, Constants::ROAD_Y_TOP - Constants::SIDEWALK_HEIGHT});
        m_sidewalkTop.setFillColor(sf::Color(78, 82, 102));

        m_sidewalkBottom.setPosition({0.f, Constants::ROAD_Y_BOTTOM});
        m_sidewalkBottom.setFillColor(sf::Color(64, 68, 90));

        m_roadSurface.setPosition({0.f, Constants::ROAD_Y_TOP});
        m_roadSurface.setFillColor(sf::Color(42, 46, 68));

        setupTrees();
        setupLamps();
    }

    // Animated lane dividers and gentle streetlight halos work in both modes
    setupLaneLines();

    for (float x : {248.f, 648.f, 892.f}) {
        sf::CircleShape halo(58.f);
        halo.setOrigin({58.f, 58.f});
        halo.setPosition({x, 96.f});
        halo.setFillColor(sf::Color(255, 210, 105, 28));
        m_ambientHalos.push_back(halo);
    }
}

void Road::setupLaneLines() {
    const float dashW = 42.f;
    const float dashH = 4.f;
    const float gap   = 34.f;

    for (int lane = 1; lane < Constants::NUM_LANES; ++lane) {
        LaneLine ll;
        const float y = Constants::ROAD_Y_TOP + lane * Constants::LANE_HEIGHT - 2.f;

        for (float x = 0.f; x < static_cast<float>(Constants::WINDOW_WIDTH) + dashW + gap;
             x += dashW + gap) {
            sf::RectangleShape dash({dashW, dashH});
            dash.setFillColor(sf::Color(200, 206, 228, 175));
            dash.setPosition({x, y});
            ll.dashes.push_back(dash);
        }
        m_laneLines.push_back(ll);
    }
}

void Road::setupStars() {
    std::mt19937 rng(42);
    std::uniform_real_distribution<float> xDist(0.f, static_cast<float>(Constants::WINDOW_WIDTH));
    std::uniform_real_distribution<float> yDist(5.f, Constants::ROAD_Y_TOP - Constants::SIDEWALK_HEIGHT - 60.f);
    std::uniform_real_distribution<float> sizeDist(0.8f, 2.2f);
    std::uniform_int_distribution<int> brightDist(150, 255);

    for (int i = 0; i < 65; ++i) {
        sf::CircleShape star(sizeDist(rng));
        const int b = brightDist(rng);
        star.setFillColor(sf::Color(static_cast<std::uint8_t>(b),
                                     static_cast<std::uint8_t>(b),
                                     static_cast<std::uint8_t>(b - 20)));
        star.setPosition({xDist(rng), yDist(rng)});
        m_stars.push_back(star);
    }
}

void Road::setupBuildings() {
    std::mt19937 rng(123);
    std::uniform_real_distribution<float> heightDist(60.f, 125.f);
    std::uniform_real_distribution<float> widthDist(55.f, 105.f);
    std::uniform_int_distribution<int> colorDist(30, 68);

    float x = 0.f;
    while (x < static_cast<float>(Constants::WINDOW_WIDTH) + 50.f) {
        Building bld;
        const float w = widthDist(rng);
        const float h = heightDist(rng);
        const float buildingY = Constants::ROAD_Y_TOP - Constants::SIDEWALK_HEIGHT - h;

        const int c = colorDist(rng);
        bld.body.setSize({w, h});
        bld.body.setPosition({x, buildingY});
        bld.body.setFillColor(sf::Color(static_cast<std::uint8_t>(c + 10),
                                        static_cast<std::uint8_t>(c),
                                        static_cast<std::uint8_t>(c + 26)));
        bld.body.setOutlineColor(sf::Color(static_cast<std::uint8_t>(c - 10),
                                           static_cast<std::uint8_t>(c - 10),
                                           static_cast<std::uint8_t>(c + 6)));
        bld.body.setOutlineThickness(1.f);

        bld.roof.setSize({w + 4.f, 5.f});
        bld.roof.setPosition({x - 2.f, buildingY - 3.f});
        bld.roof.setFillColor(sf::Color(static_cast<std::uint8_t>(c + 28),
                                        static_cast<std::uint8_t>(c + 18),
                                        static_cast<std::uint8_t>(c + 42)));

        std::uniform_int_distribution<int> litDist(0, 2);
        for (float wy = buildingY + 10.f; wy < buildingY + h - 15.f; wy += 18.f) {
            for (float wx = x + 8.f; wx < x + w - 12.f; wx += 16.f) {
                sf::RectangleShape win({10.f, 12.f});
                win.setPosition({wx, wy});
                if (litDist(rng) == 0) {
                    win.setFillColor(sf::Color(255, 224, 110, 210));
                } else {
                    win.setFillColor(sf::Color(20, 20, 38));
                }
                bld.windows.push_back(win);
            }
        }

        m_buildings.push_back(bld);
        x += w + 4.f;
    }
}

void Road::setupTrees() {
    for (float x = 70.f; x < static_cast<float>(Constants::WINDOW_WIDTH); x += 190.f) {
        Tree tree;
        const float treeY = Constants::ROAD_Y_TOP - Constants::SIDEWALK_HEIGHT + 16.f;

        tree.trunk.setSize({8.f, 26.f});
        tree.trunk.setPosition({x, treeY});
        tree.trunk.setFillColor(sf::Color(80, 50, 30));

        tree.canopy.setRadius(18.f);
        tree.canopy.setPosition({x - 14.f, treeY - 26.f});
        tree.canopy.setFillColor(sf::Color(20, 80, 34));
        tree.canopy.setOutlineColor(sf::Color(12, 58, 22));
        tree.canopy.setOutlineThickness(1.f);

        m_trees.push_back(tree);
    }

    for (float x = 130.f; x < static_cast<float>(Constants::WINDOW_WIDTH); x += 210.f) {
        Tree tree;
        const float treeY = Constants::ROAD_Y_BOTTOM + 16.f;

        tree.trunk.setSize({8.f, 26.f});
        tree.trunk.setPosition({x, treeY});
        tree.trunk.setFillColor(sf::Color(80, 50, 30));

        tree.canopy.setRadius(17.f);
        tree.canopy.setPosition({x - 13.f, treeY - 22.f});
        tree.canopy.setFillColor(sf::Color(16, 70, 28));
        tree.canopy.setOutlineColor(sf::Color(10, 50, 20));
        tree.canopy.setOutlineThickness(1.f);

        m_trees.push_back(tree);
    }
}

void Road::setupLamps() {
    for (float x = 40.f; x < static_cast<float>(Constants::WINDOW_WIDTH); x += 260.f) {
        Lamp lamp;
        const float lampY = Constants::ROAD_Y_TOP - Constants::SIDEWALK_HEIGHT + 6.f;

        lamp.pole.setSize({4.f, 48.f});
        lamp.pole.setPosition({x, lampY});
        lamp.pole.setFillColor(sf::Color(58, 60, 74));

        lamp.light.setRadius(5.f);
        lamp.light.setPosition({x - 3.f, lampY - 7.f});
        lamp.light.setFillColor(sf::Color(255, 240, 165));

        lamp.glow.setRadius(24.f);
        lamp.glow.setPosition({x - 22.f, lampY - 26.f});
        lamp.glow.setFillColor(sf::Color(255, 225, 130, 35));

        m_lamps.push_back(lamp);
    }
}

void Road::update(float dt, float scrollSpeed) {
    m_pulseTimer += dt;

    // Subtle streetlight shimmer
    const float alpha = 22.f + 12.f * std::sin(m_pulseTimer * 2.5f);
    for (auto& halo : m_ambientHalos) {
        halo.setFillColor(sf::Color(255, 210, 105, static_cast<std::uint8_t>(alpha)));
    }

    // Scroll horizontal lane markings smoothly
    const float wrapSpan = static_cast<float>(Constants::WINDOW_WIDTH) + 76.f;
    for (auto& ll : m_laneLines) {
        for (auto& dash : ll.dashes) {
            sf::Vector2f pos = dash.getPosition();
            pos.x -= scrollSpeed * dt * 0.45f;
            if (pos.x < -50.f) {
                pos.x += wrapSpan;
            }
            dash.setPosition(pos);
        }
    }
}

void Road::draw(sf::RenderTarget& target) const {
    if (m_useTexture && m_bgSprite.has_value()) {
        target.draw(*m_bgSprite);
        for (const auto& halo : m_ambientHalos) {
            target.draw(halo);
        }
        for (const auto& ll : m_laneLines) {
            for (const auto& dash : ll.dashes) {
                target.draw(dash);
            }
        }
        return;
    }

    // Procedural fallback drawing
    target.draw(m_sky);
    for (const auto& star : m_stars) {
        target.draw(star);
    }
    target.draw(m_moon);

    for (const auto& bld : m_buildings) {
        target.draw(bld.body);
        target.draw(bld.roof);
        for (const auto& win : bld.windows) {
            target.draw(win);
        }
    }

    target.draw(m_sidewalkTop);
    target.draw(m_sidewalkBottom);

    for (const auto& lamp : m_lamps) {
        target.draw(lamp.glow);
        target.draw(lamp.pole);
        target.draw(lamp.light);
    }

    for (const auto& tree : m_trees) {
        target.draw(tree.trunk);
        target.draw(tree.canopy);
    }

    target.draw(m_roadSurface);
    for (const auto& ll : m_laneLines) {
        for (const auto& dash : ll.dashes) {
            target.draw(dash);
        }
    }
}
