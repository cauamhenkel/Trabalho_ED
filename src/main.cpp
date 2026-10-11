#include "game.hpp"
#include "graphics.hpp"
#include "raylib.h"

int main(){
    InitWindow(game::screenWidth, game::screenHeight, "Trabalho Final ED");
    SetTargetFPS(game::fps);

    while (!WindowShouldClose()) {
        drawGame();
    }

    CloseWindow();
    return 0;
}