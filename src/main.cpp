#include "game.hpp"
#include "graphics.hpp"
#include "raylib.h"

int main(int argc, char* argv[]){
    // descomentar esse bagulho quando a gente botar pra rodar os 2 arquivos certinho
    if (argc < 3){
        return 1;
    }
    InitWindow(Constants::ScreenWidth, Constants::ScreenHeight, "Trabalho Final ED");
    SetTargetFPS(Constants::Fps);
    // depois tenho que adicionar um cursor novo bonito
    // HideCursor();

    Game game {};

    initializeGame(game, argv);
    initializeAssets(game.assets);

    while (!WindowShouldClose() && (game.exitGame == false)){
        processGame(game);

        drawGame(game);
    }

    destroyVariables(game);
    unloadAssets(game.assets);

    CloseWindow();
    return 0;
}
