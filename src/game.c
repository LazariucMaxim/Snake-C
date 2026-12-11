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

void game_handle_input(GameState *state) {
    if (!state) return;

    if (state->screen == SCREEN_MENU) {
        if (IsKeyPressed(KEY_ONE) || IsKeyPressed(KEY_ENTER)) {
            game_reset(state, SPEED_NORMAL);
        } else if (IsKeyPressed(KEY_TWO)) {
            game_reset(state, SPEED_FAST);
        }
        return;
    }

    if (state->screen == SCREEN_PLAYING) {
        if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_SPACE)) {
            state->screen = SCREEN_PAUSED;
            return;
        }
        if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
            snake_queue_direction(state->snake, DIR_UP);
        }
        if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
            snake_queue_direction(state->snake, DIR_DOWN);
        }
        if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) {
            snake_queue_direction(state->snake, DIR_LEFT);
        }
        if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) {
            snake_queue_direction(state->snake, DIR_RIGHT);
        }
        return;
    }

    if (state->screen == SCREEN_PAUSED) {
        if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_SPACE)) {
            state->screen = SCREEN_PLAYING;
        }
        return;
    }

    if (state->screen == SCREEN_GAME_OVER || state->screen == SCREEN_WIN) {
        if (IsKeyPressed(KEY_R) || IsKeyPressed(KEY_ENTER)) {
            game_reset(state, state->base_interval);
        } else if (IsKeyPressed(KEY_M)) {
            state->screen = SCREEN_MENU;
        }
    }
}

void game_update(GameState *state, float dt) {
    if (!state || state->screen != SCREEN_PLAYING) return;

    state->move_timer += dt;
    if (state->move_timer < state->move_interval) return;
    state->move_timer -= state->move_interval;

    Vec2i next_head = snake_peek_next_head(state->snake);
    bool will_eat = state->board->has_food &&
                    next_head.x == state->board->food.x &&
                    next_head.y == state->board->food.y;

    // Wall collision
    if (board_is_out_of_bounds(state->board, next_head)) {
        state->screen = SCREEN_GAME_OVER;
        return;
    }

    // Self collision: ignore the tail cell if it is vacating on this tick
    bool ignore_tail = !will_eat;
    if (snake_occupies(state->snake, next_head, ignore_tail)) {
        state->screen = SCREEN_GAME_OVER;
        return;
    }

    snake_move(state->snake, will_eat);

    if (will_eat) {
        state->score += 10;
        state->foods_eaten++;

        if (state->score > state->high_score) {
            state->high_score = state->score;
            game_save_high_score(state, HIGHSCORE_FILE);
        }

        // Increase speed after defined food count, capped at SPEED_MIN
        if (state->foods_eaten % FOODS_PER_SPEEDUP == 0 &&
            state->move_interval > SPEED_MIN) {
            state->move_interval -= SPEED_STEP;
            if (state->move_interval < SPEED_MIN) {
                state->move_interval = SPEED_MIN;
            }
        }

        if (!board_spawn_food(state->board, state->snake)) {
            state->screen = SCREEN_WIN;
        }
    }
}

void game_load_high_score(GameState *state, const char *filename) {
    if (!state || !filename) return;
    state->high_score = 0;

    FILE *file = fopen(filename, "r");
    if (!file) return; // Missing file is handled safely

    int loaded = 0;
    if (fscanf(file, "%d", &loaded) == 1 && loaded >= 0 && loaded <= 1000000) {
        state->high_score = loaded;
    }
    fclose(file);
}

void game_save_high_score(const GameState *state, const char *filename) {
    if (!state || !filename) return;

    FILE *file = fopen(filename, "w");
    if (!file) return;

    fprintf(file, "%d\n", state->high_score);
    fclose(file);
}
