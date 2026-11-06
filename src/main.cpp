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

- Adicionar um método de verificação mais correto por parte dos hamburgueres, fazendo comparações
não apenas entre caracteres, mas dando pontos diferentes para cada estado do ingrediente
- Fazer os pontos (provavelmente vai ser muito diferente doq o sor colocou)

- Fazer alguma função para resetar alguns dados do jogo a cada novo jogo 
(chamada só no inicio para ter certeza que o pause funciona)
provavelmente vai ser no processMainMenu()
- tambem tem que salvar informações toda vez que sai do jogo para o menu

///////////////////////////////////////////////////////
Basicamente no gameplay initButtons algo assim tem que iniciar o bounds do sininho 
tem imagem de referencia para ter uma ideia
depois é só desenhar e adicionar interação

*/
