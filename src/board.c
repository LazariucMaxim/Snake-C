#include "board.h"
#include <stdlib.h>

Board *board_create(int width, int height) {
    if (width <= 0 || height <= 0) return NULL;

    Board *board = calloc(1, sizeof(Board));
    if (!board) return NULL;

    board->width = width;
    board->height = height;
    board->has_food = false;
    return board;
}

void board_destroy(Board *board) {
    free(board);
}

bool board_is_out_of_bounds(const Board *board, Vec2i pos) {
    if (!board) return true;
    return pos.x < 0 || pos.x >= board->width ||
           pos.y < 0 || pos.y >= board->height;
}

bool board_spawn_food(Board *board, const Snake *snake) {
    if (!board || !snake) return false;

    size_t total_cells = (size_t)(board->width * board->height);
    if (snake->length >= total_cells) {
        board->has_food = false;
        return false; // Board is completely full (win condition)
    }

    Vec2i *free_cells = malloc(total_cells * sizeof(Vec2i));
    if (!free_cells) return false;

    size_t free_count = 0;
    for (int y = 0; y < board->height; y++) {
        for (int x = 0; x < board->width; x++) {
            Vec2i cell = {x, y};
            if (!snake_occupies(snake, cell, false)) {
                free_cells[free_count++] = cell;
            }
        }
    }

    if (free_count == 0) {
        free(free_cells);
        board->has_food = false;
        return false;
    }

    size_t chosen = (size_t)rand() % free_count;
    board->food = free_cells[chosen];
    board->has_food = true;

    free(free_cells);
    return true;
}
