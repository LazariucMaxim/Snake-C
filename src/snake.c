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

void snake_queue_direction(Snake *snake, Direction new_dir) {
    if (!snake || snake->queue_count >= INPUT_QUEUE_CAP) return;

    // Compare against the last queued direction, or current_dir if queue is empty
    Direction ref_dir = (snake->queue_count > 0)
        ? snake->dir_queue[snake->queue_count - 1]
        : snake->current_dir;

    if (new_dir != ref_dir && !are_directions_opposite(new_dir, ref_dir)) {
        snake->dir_queue[snake->queue_count++] = new_dir;
    }
}

Vec2i snake_peek_next_head(const Snake *snake) {
    if (!snake || snake->length == 0) return (Vec2i){0, 0};

    Direction next_dir = (snake->queue_count > 0)
        ? snake->dir_queue[0]
        : snake->current_dir;

    Vec2i offset = direction_to_offset(next_dir);
    return (Vec2i){
        snake->segments[0].x + offset.x,
        snake->segments[0].y + offset.y
    };
}

void snake_move(Snake *snake, bool grow) {
    if (!snake || snake->length == 0) return;

    if (snake->queue_count > 0) {
        snake->current_dir = snake->dir_queue[0];
        for (int i = 1; i < snake->queue_count; i++) {
            snake->dir_queue[i - 1] = snake->dir_queue[i];
        }
        snake->queue_count--;
    }

    Vec2i offset = direction_to_offset(snake->current_dir);
    Vec2i new_head = {
        snake->segments[0].x + offset.x,
        snake->segments[0].y + offset.y
    };
    Vec2i old_tail = snake->segments[snake->length - 1];

    // Shift body segments forward
    for (size_t i = snake->length - 1; i > 0; i--) {
        snake->segments[i] = snake->segments[i - 1];
    }
    snake->segments[0] = new_head;
    snake->grew_last_tick = false;

    if (grow) {
        if (snake->length == snake->capacity) {
            size_t new_cap = snake->capacity * 2;
            Vec2i *tmp = realloc(snake->segments, new_cap * sizeof(Vec2i));
            if (!tmp) {
                return;
            }
            snake->segments = tmp;
            snake->capacity = new_cap;
        }
        snake->segments[snake->length] = old_tail;
        snake->length++;
        snake->grew_last_tick = true;
    }
}

bool snake_occupies(const Snake *snake, Vec2i pos, bool ignore_tail) {
    if (!snake || snake->length == 0) return false;

    size_t limit = snake->length;
    if (ignore_tail && limit > 0) {
        limit--;
    }

    for (size_t i = 0; i < limit; i++) {
        if (snake->segments[i].x == pos.x && snake->segments[i].y == pos.y) {
            return true;
        }
    }
    return false;
}