#include "snake.h"
#include <stdlib.h>

#define INITIAL_SNAKE_CAPACITY 4

bool are_directions_opposite(Direction a, Direction b) {
    return (a == DIR_UP && b == DIR_DOWN) ||
           (a == DIR_DOWN && b == DIR_UP) ||
           (a == DIR_LEFT && b == DIR_RIGHT) ||
           (a == DIR_RIGHT && b == DIR_LEFT);
}

Vec2i direction_to_offset(Direction dir) {
    switch (dir) {
        case DIR_UP:    return (Vec2i){ 0, -1};
        case DIR_DOWN:  return (Vec2i){ 0,  1};
        case DIR_LEFT:  return (Vec2i){-1,  0};
        case DIR_RIGHT: return (Vec2i){ 1,  0};
    }
    return (Vec2i){0, 0};
}

Snake *snake_create(Vec2i start_pos, size_t initial_length, Direction start_dir) {
    if (initial_length == 0) return NULL;

    Snake *snake = calloc(1, sizeof(Snake));
    if (!snake) return NULL;

    size_t cap = INITIAL_SNAKE_CAPACITY;
    while (cap < initial_length) {
        cap *= 2;
    }

    snake->segments = malloc(cap * sizeof(Vec2i));
    if (!snake->segments) {
        free(snake);
        return NULL;
    }

    snake->capacity = cap;
    snake->length = initial_length;
    snake->current_dir = start_dir;
    snake->queue_count = 0;
    snake->grew_last_tick = false;

    // Place initial segments extending backwards from the head
    Vec2i step = direction_to_offset(start_dir);
    for (size_t i = 0; i < initial_length; i++) {
        snake->segments[i].x = start_pos.x - step.x * (int)i;
        snake->segments[i].y = start_pos.y - step.y * (int)i;
    }

    return snake;
}

void snake_destroy(Snake *snake) {
    if (!snake) return;
    free(snake->segments);
    free(snake);
}