#include "game.hpp"

/* Inicialização das variáveis */
void initializeGame(Game& game, char* filenames[], GeneralAssets& assets, std::ofstream& logFile){
    game.gameState = GameState::MainMenu;

    initializeButtons(game.buttons, assets);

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
void initializeButtons(GameButtons& buttons, GeneralAssets& assets){
    initializeMainMenuButtons(buttons.mainMenuButtons, assets);
    initializePauseMenuButtons(buttons.pausedMenuButtons, assets);
}

void initializeMainMenuButtons(MainMenuButtons& buttons, GeneralAssets& assets){
    buttons.newGame.bounds = mainMenuButtonsBounds(0, 0, assets.button);
    buttons.newGame.text = "Novo jogo";

    buttons.howToPlay.bounds = mainMenuButtonsBounds(0, 1, assets.button);
    buttons.howToPlay.text = "Como jogar";

    buttons.history.bounds = mainMenuButtonsBounds(0, 2, assets.button);
    buttons.history.text = "Historico";

    buttons.options.bounds = mainMenuButtonsBounds(1, 0, assets.button);
    buttons.options.text = "Opcoes";

    buttons.credits.bounds = mainMenuButtonsBounds(1, 1, assets.button);
    buttons.credits.text = "Creditos";

    buttons.exit.bounds = mainMenuButtonsBounds(1, 2, assets.button);
    buttons.exit.text = "Sair";
}

void initializePauseMenuButtons(PausedMenuButtons& buttons, GeneralAssets& assets){
    buttons.returnToGame.bounds = pauseMenuButtonBounds(0, assets.button);
    buttons.returnToGame.text = "Voltar ao jogo";

    buttons.returnToMenu.bounds = pauseMenuButtonBounds(1, assets.button);
    buttons.returnToMenu.text = "Voltar ao menu";

    buttons.exit.bounds = pauseMenuButtonBounds(2, assets.button);
    buttons.exit.text = "Sair do jogo";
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

void readHistory(DynamicArray& history, char* filename){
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

Rectangle boundsFromWidth(float x, float y, float width, const Texture2D& image){
    if (image.width == 0){
        return {x, y, width, width};   // textura inválida: evita divisão por zero
    }
    float height = (width * (float)image.height) / (float)image.width;
    return {x, y, width, height};
}

Rectangle mainMenuButtonsBounds(int column, int row, const Texture2D& image){
    float width = (float)image.width;
    float height = (float)image.height;

    float x = Formatting::MarginLeft + column * (width + Formatting::ButtonHorizontalGap);
    float y = Formatting::MenuGridTopY + row * (height + Formatting::ButtonVerticalGap);

    return {x, y, width, height};
}

Rectangle pauseMenuButtonBounds(int row, const Texture2D& image){
    float width  = (float)image.width;
    float height = (float)image.height;

    float x = (Constants::ScreenWidth - width) / 2.0f;
    float y = Formatting::PauseMenuTopY + row * (height + Formatting::ButtonVerticalGap);

    return {x, y, width, height};
}
