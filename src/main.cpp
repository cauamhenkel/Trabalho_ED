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
- Ideia das telas:
tela principal: clientes, montagem do hambueguer, seleção de ingredientes não pereciveis e que nao precisam de preparo
tela da direita: geladeira e local onde são preparados ingredientes preparaveis, mas não pereciveis
tela da esquerda: chapa, onde se prepara os ingredientes preparaveis e pereciveis

- Alterar inicialização de variaveis pra usar {} pra maior consistência (alguns usam =)

- Fazer alguma função para resetar alguns dados do jogo a cada novo jogo 
(chamada só no inicio para ter certeza que o pause funciona)
provavelmente vai ser no processMainMenu()
- tambem tem que salvar informações toda vez que sai do jogo para o menu

// dar uma olhada depois nessas structs
- structs:
enum class IgredientState{
    NeedPreparation,
    Prepared,
    HalfReady, // pra hamburgueres que precisam ser virados
    Ready,
    Rotten     // pra quando o perecivel estraga 
};

struct Ingredient{
    char ingredient {};       // Salva qual ingrediente é
    IngredientState state {}; // salva o estado (precisa ser preparado, parcialmente preparado, está pronto, está preparado)
    int remainingTurns {};    // Salva o tempo para estragar se o ingrediente é perecivel
};

*/
