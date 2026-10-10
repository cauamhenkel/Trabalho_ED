#include "game.hpp"
#include "raylib.h"

int main() {
    const int screenWidth = 800;
    const int screenHeight = 450;
    
    InitWindow(screenWidth, screenHeight, "Teste Raylib - Trabalho Final ED");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("Raylib funcionando com sucesso!", 220, 180, 20, DARKGRAY);
        DrawCircle(screenWidth / 2, screenHeight / 2 + 40, 30, MAROON);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}