#include "raylib.h"
#include "game.h"
#include "render.h"
#include <stdlib.h>
#include <time.h>

int main(int argc, char **argv) {
    srand((unsigned int)time(NULL));

    bool test_mode = (argc > 1 && argv[1][0] == '-' && argv[1][1] == 't');
    int grid_w = test_mode ? 6 : 20;
    int grid_h = test_mode ? 6 : 15;
    int cell_size = 32;

    InitWindow(grid_w * cell_size, grid_h * cell_size + 50, "Snake-C");
    SetTargetFPS(60);

    GameState *state = game_create(grid_w, grid_h, test_mode);
    if (!state) {
        CloseWindow();
        return 1;
    }

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        game_handle_input(state);
        game_update(state, dt);

        BeginDrawing();
        ClearBackground(RAYWHITE);
        render_game(state, cell_size);
        EndDrawing();
    }

    game_destroy(state);
    CloseWindow();
    return 0;
}