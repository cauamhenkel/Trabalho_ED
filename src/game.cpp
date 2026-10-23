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
    initializeGameplayButtons(buttons.gameplayButtons, assets.gameplayAssets);
    initializeMainMenuButtons(buttons.mainMenuButtons, assets.mainMenuAssets);
    initializePauseMenuButtons(buttons.pausedMenuButtons, assets.pausedMenuAssets);
}

void initializeGameplayButtons(Button buttons[], GameplayAssets& assets){

}

void initializeMainMenuButtons(Button buttons[], MainMenuAssets& assets){
    // botoes de novo jogo e sair
    float bigButtonWidth {Constants::xUnit * 28};
    float bigButtonLeftMargin {Constants::xUnit * 10};

    // outros 4 botoes
    float smallButtonWidth {bigButtonWidth / 2.2f};
    float smallButtonLeftMargin {Constants::xUnit * 11};
    float smallButtonRightMargin {Constants::xUnit};

    // acertando o x dos botoes direitos para ficarem centralizados
    float rightSmallButtonsXPos {bigButtonLeftMargin + bigButtonWidth - smallButtonWidth - smallButtonRightMargin};
    float yMargin {Constants::yUnit * 2};

    // primeira linha de botoes
    float firstRowHeight {heightFromWidth(assets.buttons[MMButtons::NewGameTex].normal, bigButtonWidth)};
    float initYPos {Constants::yUnit * 40};
    buttons[MMButtons::NewGame] = {bigButtonLeftMargin, initYPos, bigButtonWidth, firstRowHeight};
    
    // botoes da segunda e terceira linha tem a mesma altura
    float secondAndThirdRowHeight {heightFromWidth(assets.buttons[MMButtons::OptionsTex].normal, smallButtonWidth)};
    
    // segunda linha de botoes
    float secondRowPosY {(initYPos + firstRowHeight + yMargin)};
    buttons[MMButtons::Options] = {smallButtonLeftMargin, secondRowPosY, smallButtonWidth, secondAndThirdRowHeight};
    buttons[MMButtons::HowToPlay] = {rightSmallButtonsXPos, secondRowPosY, smallButtonWidth, secondAndThirdRowHeight};

    // terceira linha de botoes
    float thirdRowPosY {secondRowPosY + secondAndThirdRowHeight + yMargin};
    buttons[MMButtons::History] = {smallButtonLeftMargin, thirdRowPosY, smallButtonWidth, secondAndThirdRowHeight};
    buttons[MMButtons::Credits] = {rightSmallButtonsXPos, thirdRowPosY, smallButtonWidth, secondAndThirdRowHeight};

    // quarta linha de botoes
    float forthRowHeight {heightFromWidth(assets.buttons[MMButtons::ExitTex].normal, bigButtonWidth)};
    float forthRowPosY {thirdRowPosY + secondAndThirdRowHeight + yMargin};
    buttons[MMButtons::Exit] = {bigButtonLeftMargin, forthRowPosY, bigButtonWidth, forthRowHeight};
}

void initializePauseMenuButtons(Button buttons[], PausedMenuAssets& assets){
    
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
    Button* buttons {game.buttons.mainMenuButtons};

    updateButtons(buttons, MMButtons::Count);

    if (buttons[MMButtons::NewGame].isClicked()){
        game.gameState = GameState::InGame;
        // inserir função para reiniciar dados do jogo
    }
    if (buttons[MMButtons::Options].isClicked()){
        game.gameState = GameState::Options;
    }
    if (buttons[MMButtons::HowToPlay].isClicked()){
        game.gameState = GameState::HowToPlay;
    }
    if (buttons[MMButtons::History].isClicked()){
        game.gameState = GameState::History;
    }
    if (buttons[MMButtons::Credits].isClicked()){
        game.gameState = GameState::Credits;
    }
    if (buttons[MMButtons::Exit].isClicked()){
        game.exitGame = true;
    }
}

void processPausedMenu(Game& game){
    Button* buttons {game.buttons.pausedMenuButtons};

    updateButtons(buttons, PMButtons::Count);

    if (buttons[PMButtons::ReturnToGame].isClicked()){
        game.gameState = GameState::InGame;
    }
    if (buttons[PMButtons::ReturnToMenu].isClicked()){
        game.gameState = GameState::MainMenu;
    }
    if (buttons[PMButtons::Exit].isClicked()){
        game.exitGame = true;
    }
}

/* Destruição das variáveis */
void destroyGame(Game& game){
    game.gameData.orders.destroy();
    game.gameData.history.destroy();
}

/* Funções auxiliares */
void updateButtons(Button* buttons, int count){
    for (int i {0}; i < count; ++i){
        buttons[i].update();
    }
}

float widthFromHeight(Texture2D tex, float height){
    return height * (float)tex.width / (float)tex.height;
}

float heightFromWidth(Texture2D tex, float width){
    return width * (float)tex.height / (float)tex.width;
}
