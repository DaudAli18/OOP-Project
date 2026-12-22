// ============================================================
// main.cpp - Entry point for Parcel Panic: The Midnight Journey
//
// Built with SFML 3.1
// Loads sprites from assets/ and sounds from sounds/ with full
// procedural fallbacks if assets are omitted.
//
// Controls:
//   Arrow Keys / WASD  - Move the delivery scooter
//   P                  - Pause / Resume
//   M                  - Mute / Unmute sound effects
//   R                  - Restart (from Pause / Game Over / Win)
//   Enter / Space      - Start game (from Menu)
//   ESC                - Quit
// ============================================================

#include "Game.h"
#include <iostream>

int main() {
    try {
        std::cout << "=========================================\n";
        std::cout << "  PARCEL PANIC: The Midnight Journey\n";
        std::cout << "  Built with SFML 3.1\n";
        std::cout << "=========================================\n\n";

        Game game;
        game.run();

    } catch (const sf::Exception& e) {
        std::cerr << "[SFML Error] " << e.what() << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "[Error] " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
