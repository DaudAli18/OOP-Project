// ============================================================
// Package.cpp - Parcel pickup, delivery zone, and green guide arrows
// Parcel Panic: The Midnight Journey
// ============================================================
#include "Package.h"
#include "Constants.h"
#include <cmath>
#include <cstdint>
#include <filesystem>
using namespace std;

// Moves every part of the parcel together (box, ribbons, glow)
static void placeParcel(sf::RectangleShape& box, sf::RectangleShape& ribbon,
                        sf::RectangleShape& ribbonV, sf::CircleShape& glow,
                        sf::Vector2f pos) {
    const float size = Constants::PARCEL_SIZE;
    box.setPosition(pos);
    ribbon.setPosition({pos.x, pos.y + size * 0.35f});
    ribbonV.setPosition({pos.x + size * 0.44f, pos.y});
    glow.setPosition({pos.x + size * 0.5f, pos.y + size * 0.4f});
}

// Position of the arrow above the delivery zone
static sf::Vector2f arrowPosition(sf::Vector2f zonePos) {
    return {zonePos.x + Constants::DELIVERY_ZONE_W * 0.5f - 12.f, zonePos.y - 24.f};
}

Package::Package()
    : m_useTexture(false)
    , m_parcelBox({Constants::PARCEL_SIZE, Constants::PARCEL_SIZE * 0.85f})
    , m_parcelRibbon({Constants::PARCEL_SIZE, 4.f})
    , m_parcelRibbonV({4.f, Constants::PARCEL_SIZE * 0.85f})
    , m_pickupGlow(28.f)
    , m_pickupBasePos({0.f, 0.f})
    , m_pickupActive(false)
    , m_deliveryZone({Constants::DELIVERY_ZONE_W, Constants::DELIVERY_ZONE_H})
    , m_deliveryArrow(3)
    , m_deliveryActive(false)
    , m_playerCenter({512.f, 400.f})
    , m_bobTimer(0.f)
    , m_glowTimer(0.f)
    , m_rng(random_device{}())
{
    // Use the parcel image if it exists, otherwise draw shapes
    if (filesystem::exists("assets/parcel.png") &&
        m_parcelTexture.loadFromFile("assets/parcel.png")) {
        m_parcelTexture.setSmooth(false);
        m_parcelSprite.emplace(m_parcelTexture);
        m_useTexture = true;
    }

    m_parcelBox.setFillColor(sf::Color(205, 148, 66));
    m_parcelBox.setOutlineColor(sf::Color(135, 86, 30));
    m_parcelBox.setOutlineThickness(2.f);

    m_parcelRibbon.setFillColor(sf::Color(220, 50, 50));
    m_parcelRibbonV.setFillColor(sf::Color(220, 50, 50));

    m_pickupGlow.setOrigin({28.f, 28.f});
    m_pickupGlow.setFillColor(sf::Color(255, 210, 65, 55));

    m_deliveryZone.setFillColor(sf::Color(0, 210, 75, 85));
    m_deliveryZone.setOutlineColor(sf::Color(60, 255, 110));
    m_deliveryZone.setOutlineThickness(3.f);

    // Green triangle pointing down at the delivery zone
    m_deliveryArrow.setPoint(0, {0.f, 0.f});
    m_deliveryArrow.setPoint(1, {24.f, 0.f});
    m_deliveryArrow.setPoint(2, {12.f, 18.f});
    m_deliveryArrow.setFillColor(sf::Color(60, 255, 110));

    // 4 chevron (>) arrows that guide the player
    for (int i = 0; i < 4; ++i) {
        sf::ConvexShape chevron(6);
        chevron.setPoint(0, {-6.f, -8.f});
        chevron.setPoint(1, {0.f, -8.f});
        chevron.setPoint(2, {8.f, 0.f});
        chevron.setPoint(3, {0.f, 8.f});
        chevron.setPoint(4, {-6.f, 8.f});
        chevron.setPoint(5, {2.f, 0.f});
        chevron.setFillColor(sf::Color(60, 255, 100, 200));
        m_guideChevrons.push_back(chevron);
    }
}

void Package::spawnPickup() {
    // Random point on the road
    uniform_real_distribution<float> xDist(80.f, float(Constants::WINDOW_WIDTH) - 120.f);
    uniform_real_distribution<float> yDist(Constants::ROAD_Y_TOP + 35.f,
                                           Constants::ROAD_Y_BOTTOM - 70.f);

    m_pickupBasePos = {xDist(m_rng), yDist(m_rng)};
    placeParcel(m_parcelBox, m_parcelRibbon, m_parcelRibbonV, m_pickupGlow, m_pickupBasePos);
    if (m_useTexture) {
        m_parcelSprite->setPosition(m_pickupBasePos);
    }

    m_pickupActive = true;
    m_bobTimer = 0.f;
}

void Package::spawnDeliveryZone() {
    uniform_real_distribution<float> xDist(70.f, float(Constants::WINDOW_WIDTH) - 160.f);
    uniform_int_distribution<int> sideDist(0, 1);

    // Randomly choose the top or bottom curb
    float yPos;
    if (sideDist(m_rng) == 0) {
        yPos = Constants::ROAD_Y_TOP - 42.f;
    } else {
        yPos = Constants::ROAD_Y_BOTTOM - 16.f;
    }

    const sf::Vector2f pos(xDist(m_rng), yPos);
    m_deliveryZone.setPosition(pos);
    m_deliveryArrow.setPosition(arrowPosition(pos));

    m_deliveryActive = true;
    m_glowTimer = 0.f;
}

void Package::update(float dt, sf::Vector2f playerCenter) {
    m_bobTimer += dt;
    m_glowTimer += dt;
    m_playerCenter = playerCenter;

    if (m_pickupActive) {
        // Bob up and down around the spawn point (sin wave)
        const float bobOffset = sin(m_bobTimer * 4.5f) * 4.f;
        const sf::Vector2f pos(m_pickupBasePos.x, m_pickupBasePos.y + bobOffset);
        placeParcel(m_parcelBox, m_parcelRibbon, m_parcelRibbonV, m_pickupGlow, pos);

        const float glowAlpha = 40.f + 30.f * sin(m_bobTimer * 4.f);
        m_pickupGlow.setFillColor(sf::Color(255, 215, 70, static_cast<uint8_t>(glowAlpha)));

        if (m_useTexture) {
            m_parcelSprite->setPosition(pos);
        }
    }

    if (m_deliveryActive) {
        // Pulse the zone and bounce the arrow
        const float alpha = 70.f + 45.f * sin(m_glowTimer * 4.f);
        m_deliveryZone.setFillColor(sf::Color(0, 215, 80, static_cast<uint8_t>(alpha)));

        sf::Vector2f arrowPos = arrowPosition(m_deliveryZone.getPosition());
        arrowPos.y += sin(m_glowTimer * 5.f) * 4.f;
        m_deliveryArrow.setPosition(arrowPos);
    }

    updateGuideChevrons();
}

void Package::updateGuideChevrons() {
    if (!hasActiveTarget()) return;

    // Direction from player to target
    const sf::Vector2f delta = getTargetPosition() - m_playerCenter;
    const float dist = hypot(delta.x, delta.y);
    if (dist < 1.f) return;

    const sf::Vector2f dir = delta / dist;
    const float angleDeg = atan2(dir.y, dir.x) * 180.f / 3.14159265f;
    const float wave = fmod(m_glowTimer * 3.5f, 1.0f);

    for (size_t i = 0; i < m_guideChevrons.size(); ++i) {
        // Place each chevron a bit further along the direction
        const float offsetDist = 48.f + float(i) * 26.f;
        float placeDist = offsetDist;
        if (placeDist > dist * 0.7f) {
            placeDist = dist * 0.7f;    // never go past 70% of the way
        }
        m_guideChevrons[i].setPosition(m_playerCenter + dir * placeDist);
        m_guideChevrons[i].setRotation(sf::degrees(angleDeg));

        // Changing transparency creates a flowing animation
        const float phase = fmod(wave + (1.0f - float(i) * 0.22f), 1.0f);
        const auto a = static_cast<uint8_t>(90.f + 155.f * sin(phase * 3.14159f));
        if (m_deliveryActive) {
            m_guideChevrons[i].setFillColor(sf::Color(55, 255, 110, a));   // green
        } else {
            m_guideChevrons[i].setFillColor(sf::Color(255, 210, 65, a));   // yellow
        }
    }
}

void Package::draw(sf::RenderTarget& target) const {
    // Hide the chevrons when the player is close to the target
    if (hasActiveTarget()) {
        const sf::Vector2f delta = getTargetPosition() - m_playerCenter;
        if (hypot(delta.x, delta.y) > 65.f) {
            for (const auto& chevron : m_guideChevrons) {
                target.draw(chevron);
            }
        }
    }

    if (m_pickupActive) {
        target.draw(m_pickupGlow);
        if (m_useTexture) {
            target.draw(*m_parcelSprite);
        } else {
            target.draw(m_parcelBox);
            target.draw(m_parcelRibbon);
            target.draw(m_parcelRibbonV);
        }
    }

    if (m_deliveryActive) {
        target.draw(m_deliveryZone);
        target.draw(m_deliveryArrow);
    }
}

bool Package::checkPickup(sf::FloatRect playerBounds) const {
    if (!m_pickupActive) return false;
    return playerBounds.findIntersection(m_parcelBox.getGlobalBounds()).has_value();
}

bool Package::checkDelivery(sf::FloatRect playerBounds) const {
    if (!m_deliveryActive) return false;
    return playerBounds.findIntersection(m_deliveryZone.getGlobalBounds()).has_value();
}

bool Package::isPickupActive() const   { return m_pickupActive; }
bool Package::isDeliveryActive() const { return m_deliveryActive; }

void Package::setPickupActive(bool active)   { m_pickupActive = active; }
void Package::setDeliveryActive(bool active) { m_deliveryActive = active; }

bool Package::hasActiveTarget() const {
    return m_pickupActive || m_deliveryActive;
}

// Centre of the current target (delivery zone has priority)
sf::Vector2f Package::getTargetPosition() const {
    if (m_deliveryActive) {
        const sf::Vector2f pos = m_deliveryZone.getPosition();
        return {pos.x + Constants::DELIVERY_ZONE_W * 0.5f,
                pos.y + Constants::DELIVERY_ZONE_H * 0.5f};
    }
    if (m_pickupActive) {
        return {m_pickupBasePos.x + Constants::PARCEL_SIZE * 0.5f,
                m_pickupBasePos.y + Constants::PARCEL_SIZE * 0.4f};
    }
    return {Constants::WINDOW_WIDTH * 0.5f, Constants::WINDOW_HEIGHT * 0.5f};
}

void Package::reset() {
    m_pickupActive = false;
    m_deliveryActive = false;
    m_bobTimer = 0.f;
    m_glowTimer = 0.f;
}
