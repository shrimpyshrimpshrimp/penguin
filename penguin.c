#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>

int main(void)
{
    InitWindow(800, 600, "Penguin");
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Hello, World!", 20, 20, 20, BLACK);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}