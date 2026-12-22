# Parcel Panic: The Midnight Journey

A midnight top-down 2D delivery arcade game written in **C++17** using **SFML 3.1**.

Ride your scooter across busy midnight city streets, dodge moving cars and road hazards, grab glowing parcels, and follow the green chevron arrows to each delivery zone before the timer hits zero!

---

## Project Structure

```text
ParcelPanic/
├── main.cpp              # Entry point & error handling
├── Constants.h           # Shared window, speed, road, and gameplay constants
├── Game.h / Game.cpp     # Game loop, state machine (Menu/Playing/Paused/Win/GameOver), scores.txt
├── Player.h / Player.cpp # Delivery scooter controls, diagonal normalization, invincibility, puffs
├── Vehicle.h / Vehicle.cpp # Individual moving car/taxi/truck with headlight beam & sprite support
├── Traffic.h / Traffic.cpp # Lane traffic spawner and collision bounds manager
├── Obstacle.h / Obstacle.cpp # Static road cones, construction barriers, and potholes
├── Package.h / Package.cpp   # Parcel pickup, delivery curb zones, and animated green guide chevrons
├── Road.h / Road.cpp     # Midnight city background, animated lane dashes, streetlight halos
├── HUD.h / HUD.cpp       # Top-left Deliveries/Score card, lives, timer clock, bottom-left mini-radar
├── SoundManager.h / SoundManager.cpp # WAV loader with procedural SFML 3.1 synthesis fallback
├── assets/               # Sprites, city background, Tuffy font, and game state preview screens
├── sounds/               # Sound effects (pickup, crash, delivery, win, lose, tick)
├── scores.txt            # Persistent high score storage
├── CMakeLists.txt        # CMake build configuration (auto-finds SFML 3.1)
└── Makefile              # GNU Make build file
```

---

## Controls

| Key | Action |
|-----|--------|
| `Arrow Keys` / `WASD` | Steer delivery scooter |
| `Enter` / `Space` | Start game (from Menu) |
| `P` | Pause / Resume |
| `M` | Mute / Unmute sound effects |
| `R` | Restart game (from Pause / Game Over / Win) |
| `ESC` | Quit game |

---

## Gameplay Rules

1. **Pick up a parcel** glowing on the road (`+50` points).
2. **Follow the green chevron arrows** (and bottom-left mini-radar dot) to the pulsing green delivery curb zone (`+150` points).
3. **Avoid traffic & road obstacles** (cars, taxis, trucks, cones, barriers, potholes). Hitting one costs 1 life (of 3) and drops any carried parcel, granting 2 seconds of blinking invincibility.
4. **Complete 5 deliveries per level** before the `02:00` timer runs out across **5 increasingly fast levels** to win!
5. Your highest score is saved automatically to `scores.txt`.

---

## How to Build & Run

### Option 1: Using an existing Visual Studio / Code::Blocks SFML 3.1 Project
1. Extract all files into your project root folder.
2. Add all `.cpp` and `.h` files to your IDE project (making sure C++17 is enabled).
3. Ensure `assets/`, `sounds/`, and `scores.txt` sit in the working directory when running (and SFML 3.1 `.dll` files are accessible on Windows).
4. Build and run `main.cpp`.

### Option 2: CMake + Visual Studio (Windows)
```powershell
cmake -B build -DCMAKE_PREFIX_PATH="C:/SFML-3.1.0"
cmake --build build --config Release
.\build\Release\ParcelPanic.exe
```

### Option 3: CMake / Make (Linux / macOS)
```bash
cmake -B build
cmake --build build
./build/ParcelPanic
```
*(Or with `make && ./ParcelPanic` if using a matching g++ + SFML 3.1 toolchain.)*

---

## OOP Design Highlights (For Viva / Presentation)

- **Composition (`Game`)**: `Game` owns and coordinates `Player`, `Traffic`, `ObstacleManager`, `Package`, `Road`, `HUD`, and `SoundManager`.
- **Encapsulation (`Player`, `Package`, `Vehicle`)**: Positions, hitboxes, timers, and carrying state are private and updated strictly through clean public methods.
- **Polymorphic Render Target (`sf::RenderTarget&`)**: All `draw()` methods target SFML's `sf::RenderTarget` base class, allowing seamless rendering to both `sf::RenderWindow` and off-screen `sf::RenderTexture`.
- **Resilient Asset Loading (RAII + Fallback)**: Images, `assets/font.ttf`, and `sounds/*.wav` load cleanly when present and gracefully fall back to procedural SFML shapes/waveforms if absent.
