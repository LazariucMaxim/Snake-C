#ifndef GAME_H
#define GAME_H

#include "types.h"
#include "snake.h"
#include "board.h"

typedef struct {
    GameScreen screen;
    Snake *snake;
    Board *board;
    int score;
    int high_score;
    int foods_eaten;
    float move_timer;
    float move_interval;
    float base_interval;
    bool is_test_mode;
} GameState;

GameState *game_create(int grid_w, int grid_h, bool test_mode);
void game_destroy(GameState *state);
void game_reset(GameState *state, float start_interval);

void game_handle_input(GameState *state);
void game_update(GameState *state, float dt);

void game_load_high_score(GameState *state, const char *filename);
void game_save_high_score(const GameState *state, const char *filename);

#endif