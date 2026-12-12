#include "raylib.h"

int main()
{
    InitWindow(1205, 771, "ZShell");

    SetWindowPosition(100, 100);
    SetWindowState(FLAG_WINDOW_TOPMOST);
    SetTargetFPS(60);

    Texture2D background = LoadTexture("trans.png");

    if (background.id == 0)
    {
        CloseWindow();
        return 1;
    }

    while (!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(BLACK);

        DrawTexturePro(
            background,
            {0, 0, (float)background.width, (float)background.height},
            {0, 0, (float)GetScreenWidth(), (float)GetScreenHeight()},
            {0, 0},
            0.0f,
            WHITE
        );

        EndDrawing();
    }

    UnloadTexture(background);
    CloseWindow();

    return 0;
}