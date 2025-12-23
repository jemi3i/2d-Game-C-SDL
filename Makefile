CC ?= gcc

CFLAGS ?= -Wall -Wextra -Wpedantic -O2 -g

SDL_CFLAGS := $(shell sdl-config --cflags 2>/dev/null || pkg-config --cflags sdl 2>/dev/null || pkg-config --cflags SDL 2>/dev/null)
SDL_LIBS   := $(shell sdl-config --libs   2>/dev/null || pkg-config --libs   sdl 2>/dev/null || pkg-config --libs   SDL 2>/dev/null)

IMG_CFLAGS := $(shell pkg-config --cflags SDL_image 2>/dev/null)
IMG_LIBS   := $(shell pkg-config --libs   SDL_image 2>/dev/null)

GFX_CFLAGS := $(shell pkg-config --cflags SDL_gfx 2>/dev/null)
GFX_LIBS   := $(shell pkg-config --libs   SDL_gfx 2>/dev/null)

BIN_DIR := buikd
BIN := $(BIN_DIR)/game

SRC := src/main.c src/player.c src/monster.c src/collision.c
OBJ := $(SRC:src/%.c=$(BIN_DIR)/%.o)

.PHONY: all run clean

all: $(BIN)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

$(BIN_DIR)/%.o: src/%.c | $(BIN_DIR)
	$(CC) $(CFLAGS) $(SDL_CFLAGS) $(IMG_CFLAGS) $(GFX_CFLAGS) -I include -c $< -o $@

$(BIN): $(OBJ)
	$(CC) $(OBJ) -o $@ $(SDL_LIBS) $(IMG_LIBS) $(GFX_LIBS) -lSDL_ttf

run: $(BIN)
	./$(BIN)

clean:
	rm -f $(BIN_DIR)/*.o $(BIN)
