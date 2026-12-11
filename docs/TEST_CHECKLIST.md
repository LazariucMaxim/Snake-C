# Test Checklist & Memory Audit

## Functional & Edge-Case Verification
- [x] **Dynamic growth (`realloc`):** Grew snake past initial capacity (4 -> 8 -> 16); all body segments remained ordered without corruption.
- [x] **Memory check across restarts:** Ran `make asan` (`-fsanitize=address`) and `leaks --atExit -- ./snake` across multiple game restarts; confirmed 0 leaks and 0 out-of-bounds accesses.
- [x] **Food & body ordering:** Verified length increases by 1 per food item and segments follow the head path accurately.
- [x] **Wall & self collisions:** Verified collisions against all 4 grid boundaries and body segments trigger `GAME OVER`.
- [x] **Vacating tail cell:** Verified moving into the tail cell on a non-eating tick succeeds without false self-collision.
- [x] **Nearly full board & win condition:** Verified via `./snake -t` (6x6 grid) that food spawns only on remaining free cells and filling 36/36 cells triggers `YOU WIN!`.
- [x] **Pause & restart reset:** Verified `P`/`SPACE` halts simulation updates and `R`/`ENTER` resets score, length, and movement speed.
- [x] **High score file resilience:** Tested missing `highscore.txt`, persistent record saving across runs, and malformed file contents (`abc`, negative numbers) without crashes.

## Memory Audit Output
- **Tool:** AddressSanitizer (`-fsanitize=address`) & macOS `leaks`
- **Result:** 0 leaks for 0 total leaked bytes; 0 invalid memory accesses across multiple restarts.