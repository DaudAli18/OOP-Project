// ============================================================
// Game.cpp - Main game logic, state machine, game loop
// Parcel Panic: The Midnight Journey
// ============================================================
#include "Game.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <optional>
#include <sstream>
#include <vector>

Game::Game()
    : m_window(sf::VideoMode({Constants::WINDOW_WIDTH, Constants::WINDOW_HEIGHT}),
               Constants::WINDOW_TITLE)
    , m_font()
    , m_state(GameState::Menu)
    , m_score(0)
    , m_highScore(0)
    , m_level(1)
    , m_deliveriesThisLevel(0)
    , m_timeRemaining(Constants::LEVEL_TIME)
    , m_speedMultiplier(1.0f)
    , m_player()
    , m_traffic()
    , m_obstacles()
    , m_package()
    , m_road()
    , m_hud(m_font)
    , m_sound()
    , m_tickTimer(0.f)
    , m_bannerTimer(0.f)
    , m_titleText(m_font, "", 1)
    , m_subtitleText(m_font, "", 1)
    , m_instructionText(m_font, "", 1)
    , m_gameOverText(m_font, "", 1)
    , m_gameOverSubText(m_font, "", 1)
    , m_pauseText(m_font, "", 1)
    , m_winText(m_font, "", 1)
    , m_winSubText(m_font, "", 1)
    , m_finalScoreText(m_font, "", 1)
    , m_bestScoreText(m_font, "", 1)
    , m_bannerText(m_font, "", 1)
    , m_overlayBg({static_cast<float>(Constants::WINDOW_WIDTH),
                   static_cast<float>(Constants::WINDOW_HEIGHT)})
    , m_dialogBox({580.f, 410.f})
{
    m_window.setFramerateLimit(60);

    loadFont();
    loadHighScore();

    const float cx = static_cast<float>(Constants::WINDOW_WIDTH) * 0.5f;

    m_overlayBg.setFillColor(sf::Color(6, 8, 22, 185));

    m_dialogBox.setOrigin({290.f, 205.f});
    m_dialogBox.setPosition({cx, 384.f});
    m_dialogBox.setFillColor(sf::Color(14, 18, 42, 235));
    m_dialogBox.setOutlineColor(sf::Color(95, 120, 175));
    m_dialogBox.setOutlineThickness(3.f);

    // ---- Title Screen texts ----
    m_titleText.setString("PARCEL PANIC");
    m_titleText.setCharacterSize(58);
    m_titleText.setFillColor(sf::Color(255, 208, 60));
    m_titleText.setStyle(sf::Text::Bold);
    centerText(m_titleText, cx, 235.f);

    m_subtitleText.setString("The Midnight Journey");
    m_subtitleText.setCharacterSize(26);
    m_subtitleText.setFillColor(sf::Color(165, 205, 255));
    centerText(m_subtitleText, cx, 292.f);

    m_instructionText.setString(
        "Ride through midnight traffic, grab parcels, and deliver on time!\n\n"
        "Controls:\n"
        "Arrow Keys / WASD  -  Ride Scooter\n"
        "P - Pause   |   M - Mute Sound   |   ESC - Quit\n\n"
        "Press ENTER or SPACE to Start"
    );
    m_instructionText.setCharacterSize(19);
    m_instructionText.setFillColor(sf::Color(225, 230, 248));
    m_instructionText.setLineAlignment(sf::Text::LineAlignment::Center);
    centerText(m_instructionText, cx, 430.f);

    // ---- Game Over texts ----
    m_gameOverText.setString("GAME OVER");
    m_gameOverText.setCharacterSize(54);
    m_gameOverText.setFillColor(sf::Color(255, 72, 72));
    m_gameOverText.setStyle(sf::Text::Bold);
    centerText(m_gameOverText, cx, 265.f);

    m_gameOverSubText.setString("Press R or ENTER to Retry   |   ESC to Quit");
    m_gameOverSubText.setCharacterSize(20);
    m_gameOverSubText.setFillColor(sf::Color(215, 220, 238));
    centerText(m_gameOverSubText, cx, 470.f);

    // ---- Pause text ----
    m_pauseText.setString("PAUSED\n\nPress P to Resume\nPress R to Restart\nPress ESC to Quit");
    m_pauseText.setCharacterSize(28);
    m_pauseText.setFillColor(sf::Color::White);
    m_pauseText.setLineAlignment(sf::Text::LineAlignment::Center);
    centerText(m_pauseText, cx, 384.f);

    // ---- Win texts ----
    m_winText.setString("YOU WIN!");
    m_winText.setCharacterSize(56);
    m_winText.setFillColor(sf::Color(70, 255, 120));
    m_winText.setStyle(sf::Text::Bold);
    centerText(m_winText, cx, 265.f);

    m_winSubText.setString("All 5 midnight shifts completed!\n\nPress R or ENTER to Play Again   |   ESC to Quit");
    m_winSubText.setCharacterSize(20);
    m_winSubText.setFillColor(sf::Color(210, 255, 220));
    m_winSubText.setLineAlignment(sf::Text::LineAlignment::Center);
    centerText(m_winSubText, cx, 470.f);

    // ---- Score summary texts ----
    m_finalScoreText.setCharacterSize(30);
    m_finalScoreText.setFillColor(sf::Color(255, 220, 60));

    m_bestScoreText.setCharacterSize(22);
    m_bestScoreText.setFillColor(sf::Color(150, 210, 255));
    updateScoreTexts();

    // ---- Level banner ----
    m_bannerText.setCharacterSize(28);
    m_bannerText.setFillColor(sf::Color(255, 225, 80));
    m_bannerText.setStyle(sf::Text::Bold);

    // Pre-populate HUD & background traffic for a lively start backdrop
    m_traffic.spawnInitialTraffic(1);
    m_hud.update(m_score, m_highScore, m_player.getLives(), m_timeRemaining,
                 m_deliveriesThisLevel, Constants::PARCELS_PER_LEVEL,
                 m_level, m_player.hasParcel(),
                 m_player.getCenter(), m_package.getTargetPosition(),
                 m_package.hasActiveTarget());
}

bool Game::loadFont() {
    // Prefer bundled public-domain font first, then system font fallbacks
    const std::vector<std::string> fontPaths = {
        Constants::FONT_PATH,
        "font.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/calibri.ttf",
        "C:/Windows/Fonts/verdana.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/TTF/DejaVuSans.ttf",
        "/System/Library/Fonts/Helvetica.ttc"
    };

    for (const auto& path : fontPaths) {
        if (std::filesystem::exists(path) && m_font.openFromFile(path)) {
            std::cout << "[Game] Loaded font: " << path << std::endl;
            return true;
        }
    }

    std::cerr << "[Game] WARNING: No font file found. Place a .ttf file at 'assets/font.ttf'.\n";
    return false;
}

void Game::loadHighScore() {
    std::ifstream in(Constants::HIGH_SCORE_FILE);
    if (in.is_open()) {
        int loaded = 0;
        if (in >> loaded && loaded >= 0) {
            m_highScore = loaded;
        }
    }
}

void Game::saveHighScore() {
    if (m_score > m_highScore) {
        m_highScore = m_score;
        std::ofstream out(Constants::HIGH_SCORE_FILE);
        if (out.is_open()) {
            out << m_highScore << "\n";
        }
    }
}

void Game::centerText(sf::Text& text, float centerX, float centerY) {
    const sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin({bounds.position.x + bounds.size.x * 0.5f,
                    bounds.position.y + bounds.size.y * 0.5f});
    text.setPosition({centerX, centerY});
}

void Game::updateScoreTexts() {
    const float cx = static_cast<float>(Constants::WINDOW_WIDTH) * 0.5f;
    m_finalScoreText.setString("Final Score: " + std::to_string(m_score));
    centerText(m_finalScoreText, cx, 355.f);

    m_bestScoreText.setString("Best Score: " + std::to_string(m_highScore));
    if (m_state == GameState::Menu) {
        centerText(m_bestScoreText, cx, 535.f);
    } else {
        centerText(m_bestScoreText, cx, 398.f);
    }
}

void Game::run() {
    sf::Clock clock;

    while (m_window.isOpen()) {
        float dt = clock.restart().asSeconds();
        if (dt > 0.1f) dt = 0.1f;

        processEvents();

        if (m_state == GameState::Playing) {
            update(dt);
        }

        render();
    }
}

void Game::processEvents() {
    while (const std::optional event = m_window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            m_window.close();
            return;
        }

        if (const auto* keyPress = event->getIf<sf::Event::KeyPressed>()) {
            if (keyPress->code == sf::Keyboard::Key::M) {
                m_sound.toggleMute();
            }

            switch (m_state) {
                case GameState::Menu:
                    if (keyPress->code == sf::Keyboard::Key::Enter ||
                        keyPress->code == sf::Keyboard::Key::Space) {
                        startGame();
                    } else if (keyPress->code == sf::Keyboard::Key::Escape) {
                        m_window.close();
                    }
                    break;

                case GameState::Playing:
                    if (keyPress->code == sf::Keyboard::Key::P) {
                        pauseGame();
                    } else if (keyPress->code == sf::Keyboard::Key::Escape) {
                        m_window.close();
                    }
                    break;

                case GameState::Paused:
                    if (keyPress->code == sf::Keyboard::Key::P) {
                        resumeGame();
                    } else if (keyPress->code == sf::Keyboard::Key::R) {
                        startGame();
                    } else if (keyPress->code == sf::Keyboard::Key::Escape) {
                        m_window.close();
                    }
                    break;

                case GameState::GameOver:
                case GameState::Win:
                    if (keyPress->code == sf::Keyboard::Key::R ||
                        keyPress->code == sf::Keyboard::Key::Enter) {
                        startGame();
                    } else if (keyPress->code == sf::Keyboard::Key::Escape) {
                        m_window.close();
                    }
                    break;
            }
        }
    }
}

void Game::update(float dt) {
    m_timeRemaining -= dt;

    if (m_bannerTimer > 0.f) {
        m_bannerTimer -= dt;
    }

    // Play countdown tick in final 30 seconds
    if (m_timeRemaining <= 30.f && m_timeRemaining > 0.f) {
        m_tickTimer += dt;
        if (m_tickTimer >= 1.0f) {
            m_sound.playTick();
            m_tickTimer = 0.f;
        }
    }

    if (m_timeRemaining <= 0.f) {
        m_timeRemaining = 0.f;
        gameOver();
        return;
    }

    m_player.handleInput(dt);
    m_player.update(dt);
    m_traffic.update(dt, m_level);
    m_package.update(dt, m_player.getCenter());
    m_road.update(dt, 55.f * m_speedMultiplier);

    // Ensure a parcel pickup is always available when rider isn't carrying one
    if (!m_player.hasParcel() && !m_package.isPickupActive()) {
        m_package.setDeliveryActive(false);
        m_package.spawnPickup();
    }

    // Check parcel pickup
    if (!m_player.hasParcel() && m_package.checkPickup(m_player.getBounds())) {
        m_player.pickUpParcel();
        m_package.setPickupActive(false);
        m_package.spawnDeliveryZone();
        m_sound.playPickup();
        m_score += Constants::PICKUP_SCORE;
    }

    // Check parcel delivery
    if (m_player.hasParcel() && m_package.checkDelivery(m_player.getBounds())) {
        m_player.deliverParcel();
        m_package.setDeliveryActive(false);
        m_deliveriesThisLevel++;
        m_score += Constants::PARCEL_SCORE;
        m_sound.playDelivery();

        if (m_score > m_highScore) {
            saveHighScore();
        }

        if (m_deliveriesThisLevel >= Constants::PARCELS_PER_LEVEL) {
            nextLevel();
            return;
        }
    }

    checkCollisions();

    m_hud.update(m_score, std::max(m_score, m_highScore), m_player.getLives(),
                 m_timeRemaining, m_deliveriesThisLevel, Constants::PARCELS_PER_LEVEL,
                 m_level, m_player.hasParcel(),
                 m_player.getCenter(), m_package.getTargetPosition(),
                 m_package.hasActiveTarget());
}

void Game::checkCollisions() {
    if (m_player.isInvincible()) return;

    const sf::FloatRect playerBounds = m_player.getBounds();

    auto handleHit = [&]() {
        m_player.loseLife();
        m_sound.playCrash();

        if (!m_player.isAlive()) {
            gameOver();
            return true;
        }

        // Prevent soft-lock: if rider dropped a carried parcel, reset delivery & respawn pickup
        if (m_package.isDeliveryActive()) {
            m_package.setDeliveryActive(false);
            m_package.spawnPickup();
        }
        return true;
    };

    for (const auto& bounds : m_traffic.getAllBounds()) {
        if (playerBounds.findIntersection(bounds).has_value()) {
            handleHit();
            return;
        }
    }

    for (const auto& bounds : m_obstacles.getAllBounds()) {
        if (playerBounds.findIntersection(bounds).has_value()) {
            handleHit();
            return;
        }
    }
}

void Game::startGame() {
    m_state = GameState::Playing;
    m_score = 0;
    m_level = 1;
    m_deliveriesThisLevel = 0;
    m_timeRemaining = Constants::LEVEL_TIME;
    m_speedMultiplier = 1.0f;
    m_tickTimer = 0.f;

    m_player.reset();
    m_package.reset();
    m_traffic.spawnInitialTraffic(m_level);
    m_obstacles.generateForLevel(m_level);
    m_package.spawnPickup();

    m_bannerMsg = "LEVEL 1 - MIDNIGHT SHIFT!";
    m_bannerTimer = 2.0f;
    centerText(m_bannerText, static_cast<float>(Constants::WINDOW_WIDTH) * 0.5f, 120.f);

    std::cout << "[Game] Starting Level 1" << std::endl;
}

void Game::startLevel() {
    m_deliveriesThisLevel = 0;
    m_timeRemaining = Constants::LEVEL_TIME;
    m_tickTimer = 0.f;

    m_package.reset();
    m_traffic.spawnInitialTraffic(m_level);
    m_obstacles.generateForLevel(m_level);
    m_package.spawnPickup();

    m_player.setPosition({Constants::WINDOW_WIDTH / 2.f - Constants::PLAYER_WIDTH / 2.f,
                          Constants::ROAD_Y_BOTTOM - Constants::PLAYER_HEIGHT - 16.f});

    m_bannerMsg = "LEVEL " + std::to_string(m_level) + " - FASTER TRAFFIC!";
    m_bannerTimer = 2.0f;
}

void Game::nextLevel() {
    m_level++;
    m_speedMultiplier += Constants::SPEED_INCREASE;

    if (m_level > Constants::MAX_LEVELS) {
        winGame();
        return;
    }

    std::cout << "[Game] Level " << m_level << " started!" << std::endl;
    startLevel();
}

void Game::gameOver() {
    m_state = GameState::GameOver;
    saveHighScore();
    updateScoreTexts();
    m_sound.playLose();

    std::cout << "[Game] Game Over! Score: " << m_score << std::endl;
}

void Game::winGame() {
    m_state = GameState::Win;
    saveHighScore();
    updateScoreTexts();
    m_sound.playWin();

    std::cout << "[Game] You Win! Score: " << m_score << std::endl;
}

void Game::pauseGame()  { m_state = GameState::Paused; }
void Game::resumeGame() { m_state = GameState::Playing; }

void Game::render() {
    renderTo(m_window);
    m_window.display();
}

void Game::renderTo(sf::RenderTarget& target) {
    target.clear(sf::Color(10, 8, 30));

    switch (m_state) {
        case GameState::Menu:     drawMenu(target);     break;
        case GameState::Playing:  drawPlaying(target);  break;
        case GameState::Paused:   drawPaused(target);   break;
        case GameState::GameOver: drawGameOver(target); break;
        case GameState::Win:      drawWin(target);      break;
    }
}

void Game::drawMenu(sf::RenderTarget& target) {
    m_road.draw(target);
    m_traffic.draw(target);

    m_overlayBg.setFillColor(sf::Color(6, 8, 22, 180));
    target.draw(m_overlayBg);
    target.draw(m_dialogBox);

    target.draw(m_titleText);
    target.draw(m_subtitleText);
    target.draw(m_instructionText);

    // Update best score text for menu placement
    sf::Text bestLine = m_bestScoreText;
    centerText(bestLine, static_cast<float>(Constants::WINDOW_WIDTH) * 0.5f, 540.f);
    target.draw(bestLine);
}

void Game::drawPlaying(sf::RenderTarget& target) {
    m_road.draw(target);
    m_obstacles.draw(target);
    m_package.draw(target);
    m_traffic.draw(target);
    m_player.draw(target);
    m_hud.draw(target);

    if (m_bannerTimer > 0.f) {
        sf::Text banner = m_bannerText;
        banner.setString(m_bannerMsg);
        centerText(banner, static_cast<float>(Constants::WINDOW_WIDTH) * 0.5f, 120.f);
        target.draw(banner);
    }
}

void Game::drawPaused(sf::RenderTarget& target) {
    drawPlaying(target);

    m_overlayBg.setFillColor(sf::Color(6, 8, 22, 185));
    target.draw(m_overlayBg);
    target.draw(m_dialogBox);
    target.draw(m_pauseText);
}

void Game::drawGameOver(sf::RenderTarget& target) {
    m_road.draw(target);
    m_obstacles.draw(target);
    m_traffic.draw(target);
    m_player.draw(target);

    m_overlayBg.setFillColor(sf::Color(55, 6, 12, 185));
    target.draw(m_overlayBg);
    target.draw(m_dialogBox);

    target.draw(m_gameOverText);
    target.draw(m_finalScoreText);
    target.draw(m_bestScoreText);
    target.draw(m_gameOverSubText);
}

void Game::drawWin(sf::RenderTarget& target) {
    m_road.draw(target);
    m_player.draw(target);

    m_overlayBg.setFillColor(sf::Color(6, 42, 18, 185));
    target.draw(m_overlayBg);
    target.draw(m_dialogBox);

    target.draw(m_winText);
    target.draw(m_finalScoreText);
    target.draw(m_bestScoreText);
    target.draw(m_winSubText);
}
