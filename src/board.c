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
