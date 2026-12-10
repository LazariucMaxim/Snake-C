#ifndef BOARD_H
#define BOARD_H

#include "types.h"
#include "snake.h"

typedef struct {
    int width;
    int height;
    Vec2i food;
    bool has_food;
} Board;

Board *board_create(int width, int height);
void board_destroy(Board *board);

bool board_is_out_of_bounds(const Board *board, Vec2i pos);
// Возвращает false, если свободных клеток не осталось (победа!)
bool board_spawn_food(Board *board, const Snake *snake);

#endif