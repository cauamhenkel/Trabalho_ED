#include "game.hpp"
#include "graphics.hpp"
#include "raylib.h"

int main(){
    Game game {};

    initializeGame(game);

    InitWindow(Game::ScreenWidth, Game::ScreenHeight, "Trabalho Final ED");
    SetTargetFPS(Game::Fps);

    while (!WindowShouldClose()) {
        processGame(game);

        drawGame(game);
    }

    CloseWindow();
    return 0;
}
