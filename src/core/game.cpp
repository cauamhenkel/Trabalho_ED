#include "game.hpp"

/* Inicialização das variáveis */
void initializeGame(Game& game, char* filenames[], std::ofstream& logFile){
    game.gameState = GameState::MainMenu;

    initializeButtons(game.buttons, game.assets);

    /* Log e abertura de arquivos */
    logFile<<"Loading Stats: \n\n";

    Timer t {};
    double loadTime {};

    // leitura do arquivo de pedidos
    timer_iniciar(&t);
    readOrders(game.gameData.orders, filenames[1]);
    loadTime = timer_parar(&t);

    // escrita no log
    logFile<<"AVL:\n"<<
    "Number of inserted Nodes: "<<game.gameData.orders.numNodes<<"\n"<<
    "Height of tree: "<<avlHeight(game.gameData.orders.data)+1<<"\n"<<
    "Number of rotations: "<<game.gameData.orders.numRotations<<"\n"<<
    "Time to Load: "<<loadTime<<"\n\n";

    // leitura do arquivo de histórico
    timer_iniciar(&t);
    readHistory(game.history, filenames[2]);
    loadTime = timer_parar(&t);

    // escrita no log
    logFile<<"History:\n"<<
    "Number of loaded entries: "<<game.history.size<<"\n"<<
    "Time to Load: "<<loadTime<<"\n\n";

    timer_iniciar(&t);
    game.history.sort(false);
    loadTime= timer_parar(&t);

    logFile<<"Sort of History time (debug): "<<loadTime<<"\n\n";
}

void initializeButtons(GameButtons& buttons, Assets& assets){
    initializeGameplayButtons(buttons.gameplayButtons, assets.gameplayAssets);
    initializeMainMenuButtons(buttons.mainMenuButtons, assets.mainMenuAssets);
    initializePauseMenuButtons(buttons.pausedMenuButtons, assets.pausedMenuAssets);
}

void readOrders(Orders& orders, char* filename){
    std::ifstream ordersFile(filename);
    if (!ordersFile.is_open()){
        std::cerr << "Erro: nao foi possivel abrir " << filename << '\n';
        return;
    }

    Order data {};
    std::string ord;
    int cod;

    while(ordersFile>>cod>>ord){
        data.code=cod;
        data.order=ord;
        orders.insert(data);
    }
}

void readHistory(History& history, char* filename){
    std::ifstream historyFile(filename);
    if (!historyFile.is_open()){
        std::cerr << "Erro: nao foi possivel abrir " << filename << '\n';
        return;
    }

    HistoryEntry data {};
    std::string name;
    int points;
    while (getline(historyFile, name) && historyFile>>points){
        historyFile.ignore(); //pula o \n q sobra
        data.name=name;
        data.points=points;
        history.insertEnd(data);
    }
}

/* Lógica do jogo */
void processGame(Game& game){
    switch (game.gameState){
    case GameState::InGame:
        processGameplay(game);
        break;
    case GameState::MainMenu:
        processMainMenu(game);
        break;
    case GameState::PauseMenu:
        processPausedMenu(game);
        break;
    // etc...
    }
}

/* Destruição das variáveis */
void destroyGame(Game& game){
    game.gameData.orders.destroy();
    game.history.destroy();
}


