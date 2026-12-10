#ifndef SNAKE_H
#define SNAKE_H

#include "types.h"

#define INPUT_QUEUE_CAP 2

typedef struct {
    Vec2i *segments;      // Динамический массив (heap), segments[0] — голова
    size_t length;        // Активное количество сегментов
    size_t capacity;      // Текущая вместимость (удваивается через realloc)
    Direction current_dir;
    Direction dir_queue[INPUT_QUEUE_CAP];
    int queue_count;
    bool grew_last_tick;
} Snake;

Snake *snake_create(Vec2i start_pos, size_t initial_length, Direction start_dir);
void snake_destroy(Snake *snake);

void snake_queue_direction(Snake *snake, Direction new_dir);
Vec2i snake_peek_next_head(const Snake *snake);
void snake_move(Snake *snake, bool grow);

bool snake_occupies(const Snake *snake, Vec2i pos, bool ignore_tail);

#endif