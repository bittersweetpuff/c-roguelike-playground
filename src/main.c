#include "raylib.h"
#include "flecs.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include "lib/glyph.h"

#define CODE_PAGE_COLUMNS 16
#define CODE_PAGE_TILE_SIZE 8
#define TILE_SIZE 16


typedef struct Position
{
    int32_t x;
    int32_t y;
} Position;

typedef struct Renderable
{
    uint8_t glyph;
    Color fg;
    Color bg;
} Renderable;

typedef struct State
{
    ecs_world_t *world;
} State;

void state_tick(State game_state)
{
    ecs_query_t *q = ecs_query(game_state.world, {
      .terms = {
        { ecs_id(Position) }, { ecs_id(Renderable) },
      }
    });

    ecs_iter_t it = ecs_query_iter(game_state.world, q);

    // Outer loop: matching tables
    while (ecs_query_next(&it)) {
      Position *p = ecs_field(&it, Position, 0); // 1st term
      Renderable *r = ecs_field(&it, Renderable, 1); // 2nd term

      // Inner loop: entities in table
      for (int32_t i = 0; i < it.count; i += 1) {
          draw_renderable()
      }
    }
}

void draw_renderable(Texture2D tileset, Renderable renderable, int32_t x, int32_t y)
{
    /* Rectangle we extract form tileset, with ASCII character */
    Rectangle src = {
        (renderable.glyph % 16) * CODE_PAGE_TILE_SIZE,
        (renderable.glyph / 16) * CODE_PAGE_TILE_SIZE,
        CODE_PAGE_TILE_SIZE,
        CODE_PAGE_TILE_SIZE
    };

    /* Rectangle we render on */
    Rectangle dst = {
        x,
        y,
        TILE_SIZE,
        TILE_SIZE
    };

    DrawTexturePro(tileset, src, dst, (Vector2){0,0}, 0.0f, renderable.fg);

}



int main(void)
{
    InitWindow(800, 600, "Roguelike");

    State gs = {
        .world = ecs_init()
    };
    ECS_COMPONENT(gs.world, Position);
    ECS_COMPONENT(gs.world, Renderable);

    while (!WindowShouldClose())
    {
        ecs_progress(gs.world, 0);

        BeginDrawing();
        ClearBackground(BLACK);
        DrawText("Hello my dear roguelike", 20, 20, 20, RAYWHITE);
        EndDrawing();
    }

    ecs_fini(gs.world);
    CloseWindow();
}
