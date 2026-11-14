#include "game.hpp"

/* Inicialização das variáveis */
void initializeGame(Game& game, char* filenames[]){
    game.gameState = GameState::MainMenu;

    initializeButtons(game.buttons, game.assets);

    /* Log e abertura de arquivos */
    game.logFile.open("medicoes.log");
    game.logFile<<"Loading Stats: \n\n";

    Timer t {};
    double loadTime {};

    // leitura do arquivo de pedidos
    timer_iniciar(&t);
    readOrders(game.gameData.orders, filenames[1]);
    loadTime = timer_parar(&t);

    // escrita no log
    game.logFile<<"AVL:\n"<<
    "Number of inserted Nodes: "<<game.gameData.orders.numNodes<<"\n"<<
    "Height of tree: "<<avlHeight(game.gameData.orders.data)+1<<"\n"<<
    "Number of rotations: "<<game.gameData.orders.numRotations<<"\n"<<
    "Time to Load: "<<loadTime<<"\n\n";

    // leitura do arquivo de histórico
    timer_iniciar(&t);
    readHistory(game.history, filenames[2]);
    loadTime = timer_parar(&t);

    // escrita no log
    game.logFile<<"History:\n"<<
    "Number of loaded entries: "<<game.history.size<<"\n"<<
    "Time to Load: "<<loadTime<<"\n\n";

    // abrindo o arquivo para escrever como append
    game.historyFile.open(filenames[2], std::ios::app);
}

void initializeButtons(GameButtons& buttons, Assets& assets){
    initializeGameplayButtons(buttons.gameplayButtons, assets.gameplayAssets);
    initializeMainMenuButtons(buttons.mainMenuButtons, assets.mainMenuAssets);
    initializePauseMenuButtons(buttons.pausedMenuButtons, assets.pausedMenuAssets);
    initializeHowToPlayButtons(buttons.howToPlayButton, assets.howToPlayAssets);
    initializeHystoryButtons(buttons.historyButtons, assets.historyAssets);
    initializeOptionsButtons(buttons.optionsButton, assets.optionsAssets);
    initializeCreditsButtons(buttons.creditsButton, assets.creditsAssets);
    initializePerformanceReportButtons(buttons.performanceReportButton, assets.performanceReportsAssets);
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
    case GameState::HowToPlay:
        processHowToPlay(game);
        break;
    case GameState::History:
        processHistory(game);
        break;
    case GameState::Options:
        processOptions(game);
        break;
    case GameState::Credits:
        processCredits(game);
        break;
    case GameState::PerformanceReport:
        processPerformanceReport(game);
        break;
    }
}

/* Destruição das variáveis */
void destroyGame(Game& game){
    for (int i {0} ; i < Plates::Count ; ++i){
        game.gameData.burgers[i].destroy();
    }
    
    game.gameData.orders.destroy();
    game.gameData.clients.destroy();
    game.gameData.cache.destroy();
    game.gameData.cutPile.destroy();
    game.history.destroy();
}

/* Função auxiliar do gameData.hpp */
void changeGameState(Game& game, GameState newState){
    resetButtons(game.buttons.mainMenuButtons, MMButtons::Count);
    resetButtons(game.buttons.pausedMenuButtons, PMButtons::Count);
    resetButtons(game.buttons.historyButtons, HistoryButtons::Count);

    game.gameState = newState;
}