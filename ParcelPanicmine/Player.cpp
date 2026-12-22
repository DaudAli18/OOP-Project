// ============================================================
// Player.cpp - Player (Delivery Rider) implementation
// Parcel Panic: The Midnight Journey
// ============================================================
#include "Player.h"
#include <cmath>
#include <cstdint>
#include <filesystem>
using namespace std;

// Sets fill colour, outline colour and outline thickness in one call
static void styleShape(sf::Shape& shape, sf::Color fill, sf::Color outline, float thickness) {
    shape.setFillColor(fill);
    shape.setOutlineColor(outline);
    shape.setOutlineThickness(thickness);
}

// True if either of the two keys is held down
static bool isDown(sf::Keyboard::Key first, sf::Keyboard::Key second) {
    return sf::Keyboard::isKeyPressed(first) || sf::Keyboard::isKeyPressed(second);
}

Player::Player()
    : m_useTexture(false)
    , m_useParcelTexture(false)
    , m_body({Constants::PLAYER_WIDTH, Constants::PLAYER_HEIGHT * 0.45f})
    , m_seat({Constants::PLAYER_WIDTH * 0.30f, Constants::PLAYER_HEIGHT * 0.16f})
    , m_wheelFront(8.f)
    , m_wheelBack(8.f)
    , m_parcelBox({22.f, 18.f})
    , m_riderHead(7.f)
    , m_riderBody({14.f, 20.f})
    , m_puffTimer(0.f)
    , m_lives(Constants::PLAYER_MAX_LIVES)
    , m_invincible(false)
    , m_invincibleTimer(0.f)
    , m_carryingParcel(false)
    , m_blinkTimer(0.f)
    , m_visible(true)
    , m_facingRight(true)
    , m_isMoving(false)
{
    // Scooter image
    if (filesystem::exists("assets/player.png") &&
        m_texture.loadFromFile("assets/player.png")) {
        m_texture.setSmooth(false);
        m_sprite.emplace(m_texture);
        const sf::Vector2f texSize(m_texture.getSize());
        m_sprite->setOrigin({texSize.x * 0.5f, texSize.y * 0.5f});
        m_useTexture = true;
    }

    // Carried parcel image
    if (filesystem::exists("assets/parcel.png") &&
        m_parcelTexture.loadFromFile("assets/parcel.png")) {
        m_parcelTexture.setSmooth(false);
        m_parcelSprite.emplace(m_parcelTexture);
        const sf::Vector2f pSize(m_parcelTexture.getSize());
        m_parcelSprite->setOrigin({pSize.x * 0.5f, pSize.y * 0.5f});
        m_parcelSprite->setScale({0.62f, 0.62f});
        m_useParcelTexture = true;
    }

    // Backup shapes, used when the images are missing
    styleShape(m_body, sf::Color(220, 50, 50), sf::Color(150, 30, 30), 1.f);
    m_seat.setFillColor(sf::Color(55, 58, 70));
    styleShape(m_wheelFront, sf::Color(35, 35, 42), sf::Color(125, 130, 145), 2.f);
    styleShape(m_wheelBack, sf::Color(35, 35, 42), sf::Color(125, 130, 145), 2.f);
    styleShape(m_parcelBox, sf::Color(208, 152, 66), sf::Color(135, 86, 30), 2.f);
    styleShape(m_riderHead, sf::Color(225, 56, 52), sf::Color(175, 36, 36), 1.f);
    styleShape(m_riderBody, sf::Color(52, 96, 188), sf::Color(34, 62, 135), 1.f);

    reset();
}

void Player::handleInput(float dt) {
    using Key = sf::Keyboard::Key;
    sf::Vector2f movement(0.f, 0.f);

    if (isDown(Key::Left, Key::A)) {
        movement.x -= 1.f;
        m_facingRight = false;
    }
    if (isDown(Key::Right, Key::D)) {
        movement.x += 1.f;
        m_facingRight = true;
    }
    if (isDown(Key::Up, Key::W))   movement.y -= 1.f;
    if (isDown(Key::Down, Key::S)) movement.y += 1.f;

    // Normalize so diagonal movement is not faster
    const float len = hypot(movement.x, movement.y);
    m_isMoving = (len > 0.f);
    if (m_isMoving) {
        movement /= len;
    }

    m_body.move(movement * Constants::PLAYER_SPEED * dt);

    // Keep the player inside the road and sidewalk area
    sf::Vector2f pos = m_body.getPosition();
    const float bodyH = m_body.getSize().y;
    const float minX = 8.f;
    const float maxX = float(Constants::WINDOW_WIDTH) - Constants::PLAYER_WIDTH - 8.f;
    const float minY = Constants::ROAD_Y_TOP - 28.f;
    const float maxY = Constants::ROAD_Y_BOTTOM + 22.f - bodyH;

    if (pos.x < minX) pos.x = minX;
    if (pos.x > maxX) pos.x = maxX;
    if (pos.y < minY) pos.y = minY;
    if (pos.y > maxY) pos.y = maxY;
    m_body.setPosition(pos);

    updateVisualPositions();
}

void Player::update(float dt) {
    // Blink while invincible
    if (m_invincible) {
        m_invincibleTimer -= dt;
        m_blinkTimer += dt;

        if (m_blinkTimer >= 0.1f) {
            m_visible = !m_visible;
            m_blinkTimer = 0.f;
        }

        if (m_invincibleTimer <= 0.f) {
            m_invincible = false;
            m_visible = true;
        }
    }

    // Create a smoke puff every 0.08 seconds while moving
    if (m_isMoving) {
        m_puffTimer += dt;
        if (m_puffTimer >= 0.08f) {
            m_puffTimer = 0.f;
            const sf::Vector2f pos = m_body.getPosition();
            const float tailX = m_facingRight ? (pos.x - 4.f) : (pos.x + Constants::PLAYER_WIDTH + 4.f);
            const float tailY = pos.y + m_body.getSize().y - 3.f;
            m_puffs.push_back({{tailX, tailY}, 0.f, 0.35f, 4.5f});
        }
    }

    // Move and grow each puff
    for (auto& puff : m_puffs) {
        puff.life += dt;
        puff.pos.x += (m_facingRight ? -38.f : 38.f) * dt;
        puff.pos.y -= 10.f * dt;
        puff.radius += 10.f * dt;
    }

    // Remove puffs whose lifetime is over
    for (size_t i = 0; i < m_puffs.size(); ) {
        if (m_puffs[i].life >= m_puffs[i].maxLife) {
            m_puffs.erase(m_puffs.begin() + i);   // next puff shifts into index i
        } else {
            ++i;
        }
    }
}

void Player::draw(sf::RenderTarget& target) const {
    // Smoke is drawn first so it stays behind the scooter
    for (const auto& puff : m_puffs) {
        const float ratio = 1.0f - (puff.life / puff.maxLife);   // fades out with age
        sf::CircleShape c(puff.radius);
        c.setOrigin({puff.radius, puff.radius});
        c.setPosition(puff.pos);
        c.setFillColor(sf::Color(220, 224, 240, static_cast<uint8_t>(145.f * ratio)));
        target.draw(c);
    }

    if (!m_visible) return;

    // Image version
    if (m_useTexture) {
        if (m_carryingParcel) {
            if (m_useParcelTexture) {
                target.draw(*m_parcelSprite);
            } else {
                target.draw(m_parcelBox);
            }
        }
        target.draw(*m_sprite);
        return;
    }

    // Shape version
    target.draw(m_wheelBack);
    target.draw(m_wheelFront);
    target.draw(m_body);
    target.draw(m_seat);
    target.draw(m_riderBody);
    target.draw(m_riderHead);

    if (m_carryingParcel) {
        target.draw(m_parcelBox);
    }
}

void Player::reset() {
    m_lives = Constants::PLAYER_MAX_LIVES;
    m_invincible = false;
    m_invincibleTimer = 0.f;
    m_carryingParcel = false;
    m_visible = true;
    m_blinkTimer = 0.f;
    m_facingRight = true;
    m_isMoving = false;
    m_puffs.clear();

    // Start at the bottom middle of the road
    m_body.setPosition({Constants::WINDOW_WIDTH / 2.f - Constants::PLAYER_WIDTH / 2.f,
                        Constants::ROAD_Y_BOTTOM - Constants::PLAYER_HEIGHT - 16.f});
    updateVisualPositions();
}

sf::FloatRect Player::getBounds() const {
    // Hitbox is slightly narrower than the body, to be fair to the player
    const sf::FloatRect raw = m_body.getGlobalBounds();
    return sf::FloatRect({raw.position.x + 6.f, raw.position.y - 6.f},
                         {raw.size.x - 12.f, raw.size.y + 8.f});
}

sf::Vector2f Player::getCenter() const {
    const sf::Vector2f pos = m_body.getPosition();
    const sf::Vector2f sz  = m_body.getSize();
    return {pos.x + sz.x * 0.5f, pos.y + sz.y * 0.5f};
}

sf::Vector2f Player::getPosition() const {
    return m_body.getPosition();
}

void Player::setPosition(sf::Vector2f pos) {
    m_body.setPosition(pos);
    updateVisualPositions();
}

int Player::getLives() const { return m_lives; }

void Player::loseLife() {
    if (!m_invincible && m_lives > 0) {
        m_lives--;
        setInvincible();
        m_carryingParcel = false;   // parcel is dropped when hit
    }
}

bool Player::isAlive() const      { return m_lives > 0; }
bool Player::isInvincible() const { return m_invincible; }

void Player::setInvincible() {
    m_invincible = true;
    m_invincibleTimer = Constants::INVINCIBLE_TIME;
    m_blinkTimer = 0.f;
}

bool Player::hasParcel() const { return m_carryingParcel; }
void Player::pickUpParcel()    { m_carryingParcel = true; }
void Player::deliverParcel()   { m_carryingParcel = false; }

// Keeps all sprites and shapes attached to m_body
void Player::updateVisualPositions() {
    const sf::Vector2f pos = m_body.getPosition();
    const float bw = Constants::PLAYER_WIDTH;
    const float bh = m_body.getSize().y;

    // Scooter image (flipped when facing left)
    if (m_useTexture) {
        m_sprite->setPosition({pos.x + bw * 0.5f, pos.y + bh * 0.5f - 10.f});
        m_sprite->setScale({m_facingRight ? 1.f : -1.f, 1.f});
    }

    // Carried parcel sits behind the rider
    const float rackX = m_facingRight ? (pos.x + 8.f) : (pos.x + bw - 8.f);
    const float rackY = pos.y - 6.f;
    if (m_useParcelTexture) {
        m_parcelSprite->setPosition({rackX, rackY});
    }
    m_parcelBox.setPosition({rackX - 11.f, rackY - 9.f});

    // Backup shapes
    m_wheelBack.setPosition({pos.x + 4.f, pos.y + bh - 6.f});
    m_wheelFront.setPosition({pos.x + bw - 20.f, pos.y + bh - 6.f});
    m_seat.setPosition({pos.x + bw * 0.3f, pos.y - 4.f});
    m_riderBody.setPosition({pos.x + bw * 0.35f, pos.y - 22.f});
    m_riderHead.setPosition({pos.x + bw * 0.38f, pos.y - 36.f});
}
