#include "raylib.h"
#include "flecs.h"

int main(void)
{
    InitWindow(800, 600, "Roguelike");

    ecs_world_t *world = ecs_init();

    while (!WindowShouldClose())
    {
        ecs_progress(world, 0);

        BeginDrawing();
        ClearBackground(BLACK);
        DrawText("Hello my dear roguelike", 20, 20, 20, RAYWHITE);
        EndDrawing();
    }

    ecs_fini(world);
    CloseWindow();
}
