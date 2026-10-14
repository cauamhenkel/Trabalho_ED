#include "game.hpp"

void initializeGame(Game& game, char* filenames[]){
    // argv[1] é o arquivo de pedidos
    readOrders(game.gameData.orders, filenames[1]);


}

void readOrders(NodeAvl*& avl, char* filename){
    std::ifstream ordersFile {};
    Order data {};
    /* while que le os arquivos, 
    // nesse momento avl é nullptr
    // le o primeiro item do arquivo e adiciona na arvore
    // depois disso da pra usar insert pq o ponteiro ja n vai mais ser nulo
    data << ordersFile; // arrumar essa porra dps
    avl = initialize(data);
    while (){
        // tem que arrumar pra ler direito, 
        // o arquivo obviamente n consegue ler data direto, só int/string, etc
        data << ordersFile;
        avl = avl.insert(data);
    }
    */
}


void processGame(Game& game){
    switch (game.enums.gameState){
    case GameState::InGame:
        
        break;
    case GameState::MainMenu:

        break;
    case GameState::PauseMenu:

        break;
    // etc...
    }
}

void destroyVariables(Game& game){
    // não pode destruir ainda pq não tem nenhum elemento
    //game.gameData.orders->destroy();
}