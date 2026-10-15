#include "game.hpp"
#include "graphics.hpp"

int main(int argc, char* argv[]){
    if (argc < 3){
        return 1;
    }

    InitWindow(Constants::ScreenWidth, Constants::ScreenHeight, "Trabalho Final ED");
    SetTargetFPS(Constants::Fps);
    // depois tenho que adicionar um cursor novo bonito
    // HideCursor();

    Game game {};

    // É preciso inicializar os assets antes porque algumas variáveis dependem das texturas carregadas
    initializeAssets(game.assets);
    initializeGame(game, argv, game.assets.generalAssets);

    while (!WindowShouldClose() && (game.exitGame == false)){
        processGame(game);

        drawGame(game);
    }

    destroyGame(game);
    unloadAssets(game.assets);

    CloseWindow();
    return 0;
}

/*
Coisas para lembrar:

- Fazer alguma função para resetar alguns dados do jogo a cada novo jogo 
(chamada só no inicio para ter certeza que o pause funciona)
provavelmente vai ser no processMainMenu()
*/