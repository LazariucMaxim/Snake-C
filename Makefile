CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic -g
LDFLAGS = -lraylib -lm

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
    # macOS (MacPorts prefix)
    CFLAGS += -I/opt/local/include
    LDFLAGS += -L/opt/local/lib -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo
endif

ifeq ($(OS),Windows_NT)
    # Windows (MinGW)
    LDFLAGS = -lraylib -lopengl32 -lgdi32 -lwinmm
endif

SRCS = src/main.c src/game.c src/snake.c src/board.c src/render.c
TARGET = snake

all:
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET) $(LDFLAGS)

asan:
	$(CC) $(CFLAGS) -fsanitize=address -fno-omit-frame-pointer $(SRCS) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET) $(TARGET).exe