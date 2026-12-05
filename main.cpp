#include "game.h"
#include "ui.h"
#include "raylib.h"

int main()
{
    std::random_device device;
    std::mt19937 random{ device() };
    GameState game = createGame(random);

    InitWindow(600, 700, "Memory Game");
    SetTargetFPS(60);
    while (!WindowShouldClose())
    {
        updateGame(game, GetFrameTime());
        handleInput(game, random);
        BeginDrawing();
        drawGame(game);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
