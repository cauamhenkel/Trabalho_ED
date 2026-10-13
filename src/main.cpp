#include "game.hpp"
#include "graphics.hpp"
#include "raylib.h"

int main(int argc, char* argv[]){
    if (argc < 3){
        return 1;
    }

    Game game {};

    initializeGame(game, argv);

    InitWindow(Game::ScreenWidth, Game::ScreenHeight, "Trabalho Final ED");
    SetTargetFPS(Game::Fps);

    while (!WindowShouldClose()) {
        processGame(game);

        drawGame(game);
    }

    CloseWindow();
    return 0;
}
