# Snake-C

Grid-based Snake game written in C using `raylib`.

## Dependencies & Build
- C compiler (`gcc` or `clang`, C11 standard)
- `raylib` (version 5.0+)
    - **macOS (MacPorts):** `sudo port install raylib`
    - **macOS (Homebrew):** `brew install raylib`
    - **Linux (Ubuntu/Debian):** `sudo apt install libraylib-dev`
    - **Windows (MinGW/MSYS2):** `pacman -S mingw-w64-x86_64-raylib`

### Build & Run
```bash
make
./snake
```

*(On Windows, run `.\snake.exe` after `make`.)*

### Build with AddressSanitizer (Memory Check)
```bash
make asan
./snake
```

### Test Mode (6x6 Grid for Fast Edge-Case Verification)
```bash
./snake -t
```

## Controls
- **Arrow keys / WASD:** Move snake
- **1 / ENTER:** Start game at Normal speed (on start screen)
- **2:** Start game at Fast speed (on start screen)
- **P / SPACE:** Pause / Resume
- **R / ENTER:** Restart game after Game Over / Win
- **M:** Return to Main Menu after Game Over / Win

## Data Structures
- **`GameState` (`game.h`):** Top-level state struct allocated on the heap and passed by pointer across all modules; manages screen states (`SCREEN_MENU`, `SCREEN_PLAYING`, `SCREEN_PAUSED`, `SCREEN_GAME_OVER`, `SCREEN_WIN`), movement timers, score, high score, and pointers to `Snake` and `Board`.
- **`Snake` (`snake.h`):** Stores ordered body segments in a heap-allocated dynamic array (`Vec2i *segments`) with explicit `length` and `capacity` (doubled via `realloc` upon growth), alongside a 2-step input queue (`dir_queue`) to prevent direct 180-degree turns between movement ticks[cite: 1, 2].
- **`Board` (`board.h`):** Stores grid dimensions (`width`, `height`) and active food coordinates (`Vec2i food`), spawning food strictly on unoccupied cells and detecting full-board completion[cite: 1, 2].

## Team Contributions
| Member | Modules & Responsibilities | Testing Performed |
| ------ | ------ | ------ |
| Lazariuc Maxim | `snake.h/.c`, `main.c`, `Makefile` (heap lifecycle, movement, `realloc` capacity doubling, 2-step input queue, body/tail collision checks, MacPorts/cross-platform build) | Unit tested `snake.c` with `assert` and AddressSanitizer; verified rapid turns, `realloc` expansion, and vacating tail cell entry |
| Leascenko Mihail | `board.h/.c`, `game.h/.c`, `render.h/.c` (safe food spawn, full-board win, state machine, speed progression, `raylib` UI, high score file I/O) | Unit tested `board.c`; verified full-board win in test mode (`-t`), pause/restart memory cleanup, and missing/malformed `highscore.txt` handling |