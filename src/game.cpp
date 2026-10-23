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
    readHistory(game.gameData.history, filenames[2]);
    loadTime = timer_parar(&t);

    // escrita no log
    logFile<<"History:\n"<<
    "Number of loaded entries: "<<game.gameData.history.size<<"\n"<<
    "Time to Load: "<<loadTime<<"\n\n";
}
// talvez da pra só mandar os botões ao invés do jogo todo
void initializeButtons(GameButtons& buttons, Assets& assets){
    initializeMainMenuButtons(buttons.mainMenuButtons, assets.mainMenuAssets);
    initializePauseMenuButtons(buttons.pausedMenuButtons, assets.pausedMenuAssets);
}

void initializeMainMenuButtons(MainMenuButtons& buttons, MainMenuAssets& assets){
    buttons.newGame.bounds = {300, 300, 200, 200};
}

void initializePauseMenuButtons(PausedMenuButtons& buttons, PausedMenuAssets& assets){
    
}

void readOrders(Orders& orders, char* filename){
    std::ifstream ordersFile(filename);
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

void processGameplay(Game& game){
    if (IsKeyPressed(KEY_TAB)){
        game.gameState = GameState::PauseMenu;
    }
}

void processMainMenu(Game& game){
    MainMenuButtons& buttons = game.buttons.mainMenuButtons;
    updateMainMenuButtons(buttons);

    if (buttons.newGame.isClicked()){
        game.gameState = GameState::InGame;
        // inserir função para reiniciar dados do jogo
    }
    if (buttons.howToPlay.isClicked()){
        game.gameState = GameState::HowToPlay;
    }
    if (buttons.history.isClicked()){
        game.gameState = GameState::History;
    }
    if (buttons.options.isClicked()){
        game.gameState = GameState::Options;
    }
    if (buttons.credits.isClicked()){
        game.gameState = GameState::Credits;
    }
    if (buttons.exit.isClicked()){
        game.exitGame = true;
    }
}

void updateMainMenuButtons(MainMenuButtons& buttons){
    buttons.newGame.update();
    buttons.howToPlay.update();
    buttons.history.update();
    buttons.options.update();
    buttons.credits.update();
    buttons.exit.update();
}

void processPausedMenu(Game& game){
    PausedMenuButtons& buttons = game.buttons.pausedMenuButtons;
    updatePausedMenuButtons(buttons);

    if (buttons.returnToGame.isClicked()){
        game.gameState = GameState::InGame;
    }
    if (buttons.returnToMenu.isClicked()){
        game.gameState = GameState::MainMenu;
    }
    if (buttons.exit.isClicked()){
        game.exitGame = true;
    }
}

void updatePausedMenuButtons(PausedMenuButtons& buttons){
    buttons.returnToGame.update();
    buttons.returnToMenu.update();
    buttons.exit.update();
}

/* Destruição das variáveis */
void destroyGame(Game& game){
    game.gameData.orders.destroy();
    game.gameData.history.destroy();
}

/* Funções auxiliares */
int widthFromHeight(Texture2D tex, int height){
    return height * (float)tex.width / (float)tex.height;
}

int heightFromWidth(Texture2D tex, int width){
    return width * (float)tex.height / (float)tex.width;
}
