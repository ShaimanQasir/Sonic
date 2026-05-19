# 🦔 Sonic the Hedgehog - OOP Platformer
> A comprehensive, modern 2D side-scrolling platformer engine built in C++ using **SFML**, illustrating clean Object-Oriented Software Design.

Welcome to the **Sonic the Hedgehog OOP Platformer**! This project recreates the classic high-speed platforming experience in a modern C++ architecture, complete with interactive physics, scroll engines, character managers, smart enemies, sound mixing, game saving systems, and global leaderboards.

---

## 🎮 Core Game Systems & Features

*   **Intro & Profile Manager**: Prompts users for a custom player name input at launch with retro typography before granting access to the main terminal dashboard.
*   **Asset Loading Screens**: Avoids visual hiccups by deploying a dynamic percentage-based loading bar (`0% -> 20% -> 40% -> 80% -> 100%`) during active stage generation, asset compilation, and cleanup cycles.
*   **Dynamic Platformer Physics Engine**: Implements smooth gravity, horizontal acceleration vectors, platform collisions, terminal velocity checks, and responsive jumping impulses.
*   **Playable Characters**: Commands legendary heroes (Sonic, Tails, Knuckles) managed through a dedicated `CharacterManager` that scales speeds, jump impulses, and gravity factors differently per hero.
*   **Advanced Level Scroll Engine**: Implements camera tracking that scrolls coordinates horizontally and locks bounds dynamically according to the player's physical placement.
*   **Smart Enemy AI & Projectiles**: Features diverse enemy classes with autonomous routing, tracking logic, hit detection, and ring-loss collision routines.
*   **Progressive Level Modifiers**: Experience unique gameplay mechanics across 4 high-speed stages:
    *   **Level 1**: Standard green hill zone introduction.
    *   **Level 2 (Ice Sector)**: Reduced ground friction factors for slippery sliding challenges.
    *   **Level 3 (Gravity Void)**: Altered gravitational constants requiring floaty air control.
    *   **Level 4 (Final Showdown)**: High-speed traps, obstacles, and hostiles.
*   **Persistence (Save / Load)**: Instantly saves current coordinates, level indices, scores, and health parameters to `SaveFiles/General.txt` upon exit, letting you resume your quest anytime.
*   **Leaderboard Highscore System**: Sorts top speeds and scores locally, persistently saving your rankings to show who is the fastest hedgehog.

---

## 🛠️ Software Architecture & Design Patterns

The codebase is built on strict OOP principles:
*   **Singleton/Manager Structures**: Segregates concerns into specialized manager interfaces (`LevelManager`, `CharacterManager`, `EnemyManager`, `AudioManager`, `TextureManager`, `IntroManager`).
*   **Serialization/Deserialization**: Implements file stream parsing to serialize live physics objects, layout arrays, and scores into structured text files.
*   **Decoupled Audio Manager**: Operates a background sound mixer preloading sounds once (`preloadAllGameSounds`), supporting level-specific audio loops and options-menu mute toggling.

---

## ⌨️ Controls & Input Commands

Navigate menus and speed through loops with these precise input mappings:

| Input | Action |
| :--- | :--- |
| **`A / D`** or **`Left / Right Arrows`** | High-speed horizontal running |
| **`W`** or **`Up Arrow`** or **`Space`** | Jump / Launch spin-dash attack |
| **`Escape`** | Save game state and return to Main Menu / Exit active screen |
| **`Enter`** | Confirm selection in menus / Submit name input in Intro screen |

---

## ⚙️ Compilation and Building Instructions

### Dependencies
Ensure you have a C++17 compliant compiler and the **SFML 2.5.x+** developer files configured.

### Using GCC / G++ (Linux/Mac/MinGW)
```bash
# Navigate to project root
cd Sonic

# Compile main binary linking graphics, window, system, and audio libraries
g++ -std=c++17 main.cpp -o sonic_game -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio

# Launch the platformer
./sonic_game
```

Ensure the `Data/` folder containing fonts, textures, levels, and `Audio/` containing sound loops exist in the executable directory at launch.
