#include "game.hpp"
#include "graphics.hpp"

int main(int argc, char* argv[]){
    if (argc < 3){
        return 1;
    }

    InitWindow(Constants::ScreenWidth, Constants::ScreenHeight, "Trabalho Final ED");
    SetTargetFPS(Constants::Fps);
    HideCursor();

    Game game {};

    // É preciso inicializar os assets antes porque algumas variáveis dependem das texturas carregadas
    initializeAssets(game.assets);
    initializeGame(game, argv);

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
- Ideia das telas:
tela principal: clientes, montagem do hamburguer, seleção de ingredientes não pereciveis e que nao precisam de preparo
tela da direita: geladeira e local onde são preparados ingredientes preparaveis, mas não pereciveis
tela da esquerda: chapa, onde se prepara os ingredientes preparaveis e pereciveis

tela principal: 3 pratos para os hamburgueres; tubos de molhos; picles, alface; queijos, cebola e tomate (preparados); carne, ovo e bacon preparados
tela da esquerda: chapa onde é preparado a carne, o bacon e o ovo
tela da direita: tela onde é cortado o queijo, a cebola e o tomate

- Alterar inicialização de variaveis pra usar {} pra maior consistência (alguns usam =)

- tambem tem que salvar informações toda vez que sai do jogo para o menu (fazer essa porcaria)

Locais onde algumas coisas de balanceamento estão localizadas (acho que tem q trocar essa merda, tenho q dar ideia dps)
- Remaining turns e estado pós passagem de turno estão nas funções getNewState e 
getRemainingTurns no gameplay_main_screen
- os turnos que o ingrediente ganha após ir pra pilha tão em processGriddle em gameplay_left_screen (tenho que mudar eu acho)
- sei la ir acrescentando. Ver possibilidades de deixar o balanceamento do jogo mais modular e facil de modificar
*/
