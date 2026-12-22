// ============================================================
// HUD.cpp - Heads-Up Display implementation
// Parcel Panic: The Midnight Journey
// ============================================================
#include "HUD.h"
#include "Constants.h"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>

HUD::HUD(const sf::Font& font)
    : m_deliveryText(font, "", 19)
    , m_scoreText(font, "", 19)
    , m_bestText(font, "", 14)
    , m_timerText(font, "", 24)
    , m_levelText(font, "", 17)
    , m_parcelIndicator(font, "", 15)
    , m_leftPanel({255.f, 76.f})
    , m_centerPanel({300.f, 64.f})
    , m_rightPanel({152.f, 54.f})
    , m_parcelIcon({20.f, 16.f})
    , m_parcelIconRibbon({20.f, 3.f})
    , m_coinIcon(9.f)
    , m_clockIcon(13.f)
    , m_clockHand({2.f, 9.f})
    , m_clockHandStatic({7.f, 2.f})
    , m_radarBg(56.f)
    , m_radarPlayerDot(4.5f)
    , m_radarTargetDot(5.5f)
    , m_hasTarget(false)
{
    // Top-left panel (Deliveries, Score, Best)
    m_leftPanel.setPosition({14.f, 10.f});
    m_leftPanel.setFillColor(sf::Color(12, 16, 36, 242));
    m_leftPanel.setOutlineColor(sf::Color(95, 115, 165));
    m_leftPanel.setOutlineThickness(2.f);

    // Top-center panel (Level, Lives, Status)
    m_centerPanel.setPosition({static_cast<float>(Constants::WINDOW_WIDTH) * 0.5f - 150.f, 10.f});
    m_centerPanel.setFillColor(sf::Color(12, 16, 36, 242));
    m_centerPanel.setOutlineColor(sf::Color(95, 115, 165));
    m_centerPanel.setOutlineThickness(2.f);

    // Top-right panel (Countdown Timer)
    m_rightPanel.setPosition({static_cast<float>(Constants::WINDOW_WIDTH) - 166.f, 10.f});
    m_rightPanel.setFillColor(sf::Color(12, 16, 36, 242));
    m_rightPanel.setOutlineColor(sf::Color(95, 115, 165));
    m_rightPanel.setOutlineThickness(2.f);

    // Parcel icon
    m_parcelIcon.setFillColor(sf::Color(205, 148, 66));
    m_parcelIcon.setOutlineColor(sf::Color(135, 86, 30));
    m_parcelIcon.setOutlineThickness(1.5f);
    m_parcelIcon.setPosition({26.f, 20.f});

    m_parcelIconRibbon.setFillColor(sf::Color(220, 50, 50));
    m_parcelIconRibbon.setPosition({26.f, 26.f});

    // Gold coin icon
    m_coinIcon.setFillColor(sf::Color(245, 202, 56));
    m_coinIcon.setOutlineColor(sf::Color(185, 130, 20));
    m_coinIcon.setOutlineThickness(1.5f);
    m_coinIcon.setPosition({27.f, 45.f});

    // Clock icon + hands
    const float clockX = static_cast<float>(Constants::WINDOW_WIDTH) - 150.f;
    m_clockIcon.setFillColor(sf::Color(240, 244, 255));
    m_clockIcon.setOutlineColor(sf::Color(140, 155, 195));
    m_clockIcon.setOutlineThickness(2.f);
    m_clockIcon.setPosition({clockX, 24.f});

    m_clockHand.setOrigin({1.f, 8.f});
    m_clockHand.setPosition({clockX + 13.f, 37.f});
    m_clockHand.setFillColor(sf::Color(25, 30, 55));

    m_clockHandStatic.setPosition({clockX + 13.f, 36.f});
    m_clockHandStatic.setFillColor(sf::Color(25, 30, 55));

    // Text colors
    m_deliveryText.setFillColor(sf::Color::White);
    m_scoreText.setFillColor(sf::Color(255, 222, 72));
    m_bestText.setFillColor(sf::Color(165, 185, 225));
    m_timerText.setFillColor(sf::Color::White);
    m_levelText.setFillColor(sf::Color(135, 205, 255));
    m_parcelIndicator.setFillColor(sf::Color(70, 255, 120));

    // Lives dots (3 ruby hearts)
    const float centerX = static_cast<float>(Constants::WINDOW_WIDTH) * 0.5f;
    for (int i = 0; i < Constants::PLAYER_MAX_LIVES; ++i) {
        sf::CircleShape heart(7.5f);
        heart.setOutlineColor(sf::Color(255, 200, 200));
        heart.setOutlineThickness(1.f);
        heart.setPosition({centerX + 34.f + static_cast<float>(i) * 22.f, 20.f});
        m_hearts.push_back(heart);
    }

    // Bottom-left mini-radar
    const float radarCX = 74.f;
    const float radarCY = static_cast<float>(Constants::WINDOW_HEIGHT) - 72.f;
    m_radarBg.setOrigin({56.f, 56.f});
    m_radarBg.setPosition({radarCX, radarCY});
    m_radarBg.setFillColor(sf::Color(12, 16, 34, 215));
    m_radarBg.setOutlineColor(sf::Color(105, 125, 168));
    m_radarBg.setOutlineThickness(2.5f);

    for (int i = -2; i <= 2; ++i) {
        const float offset = static_cast<float>(i) * 18.f;
        const float span = 2.f * std::sqrt(std::max(0.f, 52.f * 52.f - offset * offset));
        sf::RectangleShape hLine({span, 1.f});
        hLine.setOrigin({span * 0.5f, 0.5f});
        hLine.setPosition({radarCX, radarCY + offset});
        hLine.setFillColor(sf::Color(70, 110, 165, 90));
        m_radarGrid.push_back(hLine);

        sf::RectangleShape vLine({1.f, span});
        vLine.setOrigin({0.5f, span * 0.5f});
        vLine.setPosition({radarCX + offset, radarCY});
        vLine.setFillColor(sf::Color(70, 110, 165, 90));
        m_radarGrid.push_back(vLine);
    }

    m_radarPlayerDot.setOrigin({4.5f, 4.5f});
    m_radarPlayerDot.setFillColor(sf::Color(245, 70, 70));
    m_radarPlayerDot.setOutlineColor(sf::Color::White);
    m_radarPlayerDot.setOutlineThickness(1.f);

    m_radarTargetDot.setOrigin({5.5f, 5.5f});
    m_radarTargetDot.setFillColor(sf::Color(60, 255, 110));
    m_radarTargetDot.setOutlineColor(sf::Color::White);
    m_radarTargetDot.setOutlineThickness(1.f);
}

void HUD::update(int score, int bestScore, int lives, float timeLeft,
                 int deliveries, int totalDeliveries, int level, bool hasParcel,
                 sf::Vector2f playerCenter, sf::Vector2f targetCenter, bool hasTarget) {
    // Top-left card strings
    m_deliveryText.setString("Deliveries: " + std::to_string(deliveries) +
                             " / " + std::to_string(totalDeliveries));
    m_deliveryText.setPosition({56.f, 16.f});

    m_scoreText.setString("Score: " + std::to_string(score));
    m_scoreText.setPosition({56.f, 41.f});

    m_bestText.setString("Best: " + std::to_string(bestScore));
    m_bestText.setPosition({175.f, 46.f});

    // Top-right timer (MM:SS)
    const int totalSecs = std::max(0, static_cast<int>(timeLeft));
    const int minutes = totalSecs / 60;
    const int seconds = totalSecs % 60;
    std::ostringstream timerSS;
    timerSS << std::setfill('0') << std::setw(2) << minutes << ":"
            << std::setfill('0') << std::setw(2) << seconds;
    m_timerText.setString(timerSS.str());
    m_timerText.setPosition({static_cast<float>(Constants::WINDOW_WIDTH) - 114.f, 21.f});
    m_timerText.setFillColor(timeLeft < 30.f ? sf::Color(255, 85, 85) : sf::Color::White);

    const float angle = (1.f - timeLeft / Constants::LEVEL_TIME) * 360.f;
    m_clockHand.setRotation(sf::degrees(angle));

    // Top-center level & status
    const float centerX = static_cast<float>(Constants::WINDOW_WIDTH) * 0.5f;
    m_levelText.setString("Level " + std::to_string(level) + "/" + std::to_string(Constants::MAX_LEVELS));
    m_levelText.setPosition({centerX - 128.f, 17.f});

    for (int i = 0; i < Constants::PLAYER_MAX_LIVES; ++i) {
        m_hearts[static_cast<std::size_t>(i)].setFillColor(
            i < lives ? sf::Color(245, 55, 65) : sf::Color(55, 58, 75));
    }

    if (hasParcel) {
        m_parcelIndicator.setString("CARRYING PARCEL -> Deliver!");
        m_parcelIndicator.setFillColor(sf::Color(70, 255, 120));
    } else {
        m_parcelIndicator.setString("Pick up the glowing parcel!");
        m_parcelIndicator.setFillColor(sf::Color(255, 212, 85));
    }
    const sf::FloatRect indBounds = m_parcelIndicator.getLocalBounds();
    m_parcelIndicator.setOrigin({indBounds.position.x + indBounds.size.x * 0.5f,
                                 indBounds.position.y + indBounds.size.y * 0.5f});
    m_parcelIndicator.setPosition({centerX, 55.f});

    // Mini-radar dot mapping (map 1024x768 world onto 44px radius circle)
    const sf::Vector2f radarCenter = m_radarBg.getPosition();
    auto mapPoint = [&](sf::Vector2f worldPt) {
        const float nx = (worldPt.x / static_cast<float>(Constants::WINDOW_WIDTH)) * 2.f - 1.f;
        const float ny = (worldPt.y / static_cast<float>(Constants::WINDOW_HEIGHT)) * 2.f - 1.f;
        return sf::Vector2f{radarCenter.x + nx * 42.f, radarCenter.y + ny * 42.f};
    };

    m_radarPlayerDot.setPosition(mapPoint(playerCenter));
    m_hasTarget = hasTarget;
    if (hasTarget) {
        m_radarTargetDot.setPosition(mapPoint(targetCenter));
        m_radarTargetDot.setFillColor(hasParcel ? sf::Color(60, 255, 110)
                                                : sf::Color(255, 205, 60));
    }
}

void HUD::draw(sf::RenderTarget& target) const {
    target.draw(m_leftPanel);
    target.draw(m_centerPanel);
    target.draw(m_rightPanel);

    target.draw(m_parcelIcon);
    target.draw(m_parcelIconRibbon);
    target.draw(m_coinIcon);

    target.draw(m_clockIcon);
    target.draw(m_clockHandStatic);
    target.draw(m_clockHand);

    target.draw(m_deliveryText);
    target.draw(m_scoreText);
    target.draw(m_bestText);
    target.draw(m_timerText);
    target.draw(m_levelText);
    target.draw(m_parcelIndicator);

    for (const auto& heart : m_hearts) {
        target.draw(heart);
    }

    // Mini-radar
    target.draw(m_radarBg);
    for (const auto& line : m_radarGrid) {
        target.draw(line);
    }
    if (m_hasTarget) {
        target.draw(m_radarTargetDot);
    }
    target.draw(m_radarPlayerDot);
}
