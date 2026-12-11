#include "render.h"
#include "raylib.h"
#include <stdio.h>

void render_grid_and_entities(const GameState *state, int cell_size, int top_offset) {
    int w = state->board->width;
    int h = state->board->height;

    // Draw checkerboard grid cells
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            Color cell_color = ((x + y) % 2 == 0) ? (Color){238, 242, 235, 255}
                                                  : (Color){228, 234, 224, 255};
            DrawRectangle(x * cell_size, top_offset + y * cell_size,
                          cell_size, cell_size, cell_color);
        }
    }

    // Draw active food
    if (state->board->has_food) {
        DrawRectangle(state->board->food.x * cell_size + 3,
                      top_offset + state->board->food.y * cell_size + 3,
                      cell_size - 6, cell_size - 6, RED);
    }

    // Draw snake head and body segments
    if (state->snake) {
        for (size_t i = 0; i < state->snake->length; i++) {
            Color seg_color = (i == 0) ? DARKGREEN : GREEN;
            DrawRectangle(state->snake->segments[i].x * cell_size + 1,
                          top_offset + state->snake->segments[i].y * cell_size + 1,
                          cell_size - 2, cell_size - 2, seg_color);
        }
    }
}

void render_game(const GameState *state, int cell_size) {
    if (!state || !state->board) return;

    int top_offset = 50;
    int win_w = state->board->width * cell_size;
    int win_h = state->board->height * cell_size + top_offset;

    // Draw top HUD bar
    DrawRectangle(0, 0, win_w, top_offset, (Color){40, 48, 44, 255});
    char hud[128];
    snprintf(hud, sizeof(hud), "Score: %d   Best: %d   Len: %zu%s",
             state->score, state->high_score,
             state->snake ? state->snake->length : 0,
             state->is_test_mode ? " [TEST]" : "");
    DrawText(hud, 12, 16, 18, RAYWHITE);

    render_grid_and_entities(state, cell_size, top_offset);

    if (state->screen == SCREEN_MENU) {
        DrawRectangle(0, 0, win_w, win_h, (Color){0, 0, 0, 180});
        DrawText("SNAKE", 30, 80, 36, GREEN);
        DrawText("Move: Arrows / WASD", 30, 140, 18, RAYWHITE);
        DrawText("Pause: P / SPACE", 30, 168, 18, RAYWHITE);
        DrawText("Press [1] or [ENTER]: Normal Speed", 30, 215, 18, YELLOW);
        DrawText("Press [2]: Fast Speed", 30, 245, 18, ORANGE);
    } else if (state->screen == SCREEN_PAUSED) {
        DrawRectangle(0, 0, win_w, win_h, (Color){0, 0, 0, 150});
        DrawText("PAUSED", 30, win_h / 2 - 20, 32, YELLOW);
        DrawText("Press P or SPACE to resume", 30, win_h / 2 + 20, 18, RAYWHITE);
    } else if (state->screen == SCREEN_GAME_OVER) {
        DrawRectangle(0, 0, win_w, win_h, (Color){0, 0, 0, 180});
        DrawText("GAME OVER", 30, win_h / 2 - 40, 32, RED);
        DrawText("Press R or ENTER to restart", 30, win_h / 2 + 5, 18, RAYWHITE);
        DrawText("Press M for Main Menu", 30, win_h / 2 + 32, 18, LIGHTGRAY);
    } else if (state->screen == SCREEN_WIN) {
        DrawRectangle(0, 0, win_w, win_h, (Color){0, 0, 0, 180});
        DrawText("YOU WIN!", 30, win_h / 2 - 40, 32, GOLD);
        DrawText("Board completely filled!", 30, win_h / 2, 18, GREEN);
        DrawText("Press R or ENTER to play again", 30, win_h / 2 + 30, 18, RAYWHITE);
    }
}
