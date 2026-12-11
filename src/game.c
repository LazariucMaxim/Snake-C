#include "game.h"
#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>

#define HIGHSCORE_FILE "highscore.txt"
#define SPEED_NORMAL 0.16f
#define SPEED_FAST   0.10f
#define SPEED_MIN    0.05f
#define SPEED_STEP   0.01f
#define FOODS_PER_SPEEDUP 3

GameState *game_create(int grid_w, int grid_h, bool test_mode) {
    GameState *state = calloc(1, sizeof(GameState));
    if (!state) return NULL;

    state->board = board_create(grid_w, grid_h);
    if (!state->board) {
        free(state);
        return NULL;
    }

    state->is_test_mode = test_mode;
    state->base_interval = SPEED_NORMAL;
    state->screen = SCREEN_MENU;

    game_load_high_score(state, HIGHSCORE_FILE);
    game_reset(state, SPEED_NORMAL);
    state->screen = SCREEN_MENU;
    return state;
}

void game_destroy(GameState *state) {
    if (!state) return;
    snake_destroy(state->snake);
    board_destroy(state->board);
    free(state);
}

void game_reset(GameState *state, float start_interval) {
    if (!state || !state->board) return;

    // Free previous snake instance to guarantee zero memory leaks across restarts
    snake_destroy(state->snake);

    Vec2i start_pos = {state->board->width / 2, state->board->height / 2};
    state->snake = snake_create(start_pos, 3, DIR_RIGHT);
    if (!state->snake) {
        state->screen = SCREEN_GAME_OVER;
        return;
    }

    state->score = 0;
    state->foods_eaten = 0;
    state->move_timer = 0.0f;
    state->base_interval = start_interval;
    state->move_interval = start_interval;

    if (board_spawn_food(state->board, state->snake)) {
        state->screen = SCREEN_PLAYING;
    } else {
        state->screen = SCREEN_WIN;
    }
}
