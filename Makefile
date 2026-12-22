CC = gcc

CFLAGS = -std=c11 -Wall -Wextra -g -D_GNU_SOURCE \
    -Iexternal/raylib/src \
    -Iexternal/flecs/distr \
    -Isrc

LDFLAGS = -Lexternal/raylib/src \
    -lraylib -lm -lpthread -ldl -lrt -lX11

FLECS_OBJ = build/flecs.o
FLECS_SRC = external/flecs/distr/flecs.c

SRC = src/main.c
OBJ = build/main.o

OUT = build/game.out

$(FLECS_OBJ): $(FLECS_SRC)
	mkdir -p build
	$(CC) -std=c99 -w -D_GNU_SOURCE \
	    -Iexternal/flecs/distr \
	    -c $< -o $@

$(OBJ): $(SRC)
	mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@


raylib:
	$(MAKE) -C external/raylib/src PLATFORM=PLATFORM_DESKTOP


all: raylib $(OBJ) $(FLECS_OBJ)
	mkdir -p build
	$(CC) $(OBJ) $(FLECS_OBJ) -o $(OUT) $(LDFLAGS)

run: all
	./$(OUT)

clean:
	rm -rf build
