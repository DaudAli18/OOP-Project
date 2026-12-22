// ============================================================
// Vehicle.cpp - Single traffic vehicle implementation
// Parcel Panic: The Midnight Journey
// ============================================================
#include "Vehicle.h"
#include "Constants.h"
using namespace std;

// Sets fill colour, outline colour and a 1px outline in one call
static void styleShape(sf::Shape& shape, sf::Color fill, sf::Color outline) {
    shape.setFillColor(fill);
    shape.setOutlineColor(outline);
    shape.setOutlineThickness(1.f);
}

Vehicle::Vehicle(sf::Vector2f position, float speed, float direction,
                 VehicleType type, const sf::Texture* texture)
    : m_headlightBeam(3)
    , m_body({0.f, 0.f})
    , m_roof({0.f, 0.f})
    , m_wheelF(5.f)
    , m_wheelR(5.f)
    , m_headlight({6.f, 4.f})
    , m_speed(speed)
    , m_direction(direction)
    , m_type(type)
    , m_width(72.f)    // normal car size
    , m_height(36.f)
{
    if (m_type == VehicleType::Truck) {   // trucks are bigger
        m_width  = 104.f;
        m_height = 42.f;
    }

    m_body.setSize({m_width, m_height});
    m_body.setPosition(position);

    setupVisuals(texture);
    updateVisualPositions();
}

void Vehicle::setupVisuals(const sf::Texture* texture) {
    if (texture != nullptr) {
        m_sprite.emplace(*texture);
        const sf::Vector2f texSize(texture->getSize());
        m_sprite->setOrigin({texSize.x * 0.5f, texSize.y * 0.5f});
        m_sprite->setScale({m_direction >= 0.f ? 1.f : -1.f, 1.f});   // flip if going left
    }

    // Headlight beam (a see-through triangle)
    m_headlightBeam.setPoint(0, {0.f, 0.f});
    m_headlightBeam.setPoint(1, {42.f * m_direction, -12.f});
    m_headlightBeam.setPoint(2, {42.f * m_direction, 12.f});
    m_headlightBeam.setFillColor(sf::Color(255, 240, 140, 42));

    // Body and roof colours for each vehicle type
    sf::Color bodyColor;
    sf::Color roofColor;
    switch (m_type) {
        case VehicleType::Car:
            bodyColor = sf::Color(190, 46, 52);
            roofColor = sf::Color(140, 28, 34);
            break;
        case VehicleType::Taxi:
            bodyColor = sf::Color(238, 194, 46);
            roofColor = sf::Color(200, 160, 32);
            break;
        case VehicleType::Truck:
            bodyColor = sf::Color(118, 124, 146);
            roofColor = sf::Color(70, 115, 190);
            break;
        case VehicleType::BlueCar:
            bodyColor = sf::Color(48, 108, 212);
            roofColor = sf::Color(32, 74, 162);
            break;
    }

    m_roof.setSize({m_width * 0.5f, m_height * 0.52f});

    styleShape(m_body, bodyColor, sf::Color(25, 25, 35));
    styleShape(m_roof, roofColor, sf::Color(20, 20, 30));
    styleShape(m_wheelF, sf::Color(28, 30, 38), sf::Color(110, 118, 132));
    styleShape(m_wheelR, sf::Color(28, 30, 38), sf::Color(110, 118, 132));
    m_headlight.setFillColor(sf::Color(255, 245, 150));
}

void Vehicle::update(float dt) {
    m_body.move({m_speed * m_direction * dt, 0.f});
    updateVisualPositions();
}

void Vehicle::draw(sf::RenderTarget& target) const {
    target.draw(m_headlightBeam);

    // Draw the image if there is one, otherwise the shapes
    if (m_sprite.has_value()) {
        target.draw(*m_sprite);
        return;
    }

    target.draw(m_wheelF);
    target.draw(m_wheelR);
    target.draw(m_body);
    target.draw(m_roof);
    target.draw(m_headlight);
}

sf::FloatRect Vehicle::getBounds() const {
    // Hitbox is 4px smaller on every side, to be fair to the player
    const sf::FloatRect raw = m_body.getGlobalBounds();
    return sf::FloatRect({raw.position.x + 4.f, raw.position.y + 4.f},
                         {raw.size.x - 8.f, raw.size.y - 8.f});
}

bool Vehicle::isOffScreen() const {
    const float x = m_body.getPosition().x;
    return (x < -m_width - 80.f || x > float(Constants::WINDOW_WIDTH) + 80.f);
}

sf::Vector2f Vehicle::getPosition() const { return m_body.getPosition(); }
float Vehicle::getDirection() const       { return m_direction; }

// Keeps all parts attached to m_body
void Vehicle::updateVisualPositions() {
    const sf::Vector2f pos = m_body.getPosition();
    const bool goingRight = (m_direction > 0.f);

    if (m_sprite.has_value()) {
        m_sprite->setPosition({pos.x + m_width * 0.5f, pos.y + m_height * 0.5f});
    }

    const float frontX = goingRight ? (pos.x + m_width - 2.f) : (pos.x + 2.f);
    m_headlightBeam.setPosition({frontX, pos.y + m_height * 0.55f});

    const float roofW = m_width * 0.5f;
    const float roofH = m_height * 0.52f;
    m_roof.setPosition({pos.x + (m_width - roofW) * 0.5f, pos.y - roofH * 0.2f});
    m_wheelR.setPosition({pos.x + 8.f, pos.y + m_height - 6.f});
    m_wheelF.setPosition({pos.x + m_width - 18.f, pos.y + m_height - 6.f});

    const float lightX = goingRight ? (pos.x + m_width - 3.f) : (pos.x - 3.f);
    m_headlight.setPosition({lightX, pos.y + m_height * 0.35f});
}
