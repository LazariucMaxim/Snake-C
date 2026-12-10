CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic -g
LDFLAGS = -lraylib -lm

# Раскомментируйте для Windows (MinGW):
# LDFLAGS = -lraylib -lopengl32 -lgdi32 -lwinmm

# Раскомментируйте для macOS (Homebrew):
# CFLAGS += -I/opt/homebrew/include
# LDFLAGS += -L/opt/homebrew/lib

SRCS = src/main.c src/game.c src/snake.c src/board.c src/render.c
TARGET = snake

all:
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET) $(LDFLAGS)

asan:
	$(CC) $(CFLAGS) -fsanitize=address -fno-omit-frame-pointer $(SRCS) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET) $(TARGET).exe