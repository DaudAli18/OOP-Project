// ============================================================
// Game.h - Main game class: state machine, game loop, score saving
// Parcel Panic: The Midnight Journey
// ============================================================
#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include "Constants.h"
#include "HUD.h"
#include "Obstacle.h"
#include "Package.h"
#include "Player.h"
#include "Road.h"
#include "SoundManager.h"
#include "Traffic.h"

// Game states
enum class GameState {
    Menu,
    Playing,
    Paused,
    GameOver,
    Win
};

class Game {
public:
    Game();

    // Run the main game loop
    void run();

    // Render current state onto any RenderTarget (used by window & screenshot verification)
    void renderTo(sf::RenderTarget& target);

private:
    // Core SFML objects
    sf::RenderWindow m_window;
    sf::Font         m_font;

    // Game state
    GameState m_state;
    int   m_score;
    int   m_highScore;
    int   m_level;
    int   m_deliveriesThisLevel;
    float m_timeRemaining;
    float m_speedMultiplier;

    // Game objects (composition)
    Player          m_player;
    Traffic         m_traffic;
    ObstacleManager m_obstacles;
    Package         m_package;
    Road            m_road;
    HUD             m_hud;
    SoundManager    m_sound;

    // Timers & feedback
    float m_tickTimer;
    float m_bannerTimer;
    std::string m_bannerMsg;

    // Overlay texts
    sf::Text m_titleText;
    sf::Text m_subtitleText;
    sf::Text m_instructionText;
    sf::Text m_gameOverText;
    sf::Text m_gameOverSubText;
    sf::Text m_pauseText;
    sf::Text m_winText;
    sf::Text m_winSubText;
    sf::Text m_finalScoreText;
    sf::Text m_bestScoreText;
    sf::Text m_bannerText;

    // Overlay panel shapes
    sf::RectangleShape m_overlayBg;
    sf::RectangleShape m_dialogBox;

    // Internal methods
    void processEvents();
    void update(float dt);
    void render();

    void startGame();
    void startLevel();
    void nextLevel();
    void checkCollisions();
    void gameOver();
    void winGame();
    void pauseGame();
    void resumeGame();

    // Screen drawing helpers (target-agnostic)
    void drawMenu(sf::RenderTarget& target);
    void drawPlaying(sf::RenderTarget& target);
    void drawPaused(sf::RenderTarget& target);
    void drawGameOver(sf::RenderTarget& target);
    void drawWin(sf::RenderTarget& target);

    // Helpers
    bool loadFont();
    void loadHighScore();
    void saveHighScore();
    void updateScoreTexts();
    static void centerText(sf::Text& text, float centerX, float centerY);
};
