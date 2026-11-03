#include "main_menu.hpp"

/* Funções lógicas */
void initializeMainMenuButtons(Button buttons[], MainMenuAssets& assets){
    // botoes de novo jogo e sair
    float bigButtonWidth {Constants::XUnit * 28};
    float bigButtonLeftMargin {Constants::XUnit * 10};

    // outros 4 botoes
    float smallButtonWidth {bigButtonWidth / 2.2f};
    float smallButtonLeftMargin {Constants::XUnit * 11};
    float smallButtonRightMargin {Constants::XUnit};

    // acertando o x dos botoes direitos para ficarem centralizados
    float rightSmallButtonsXPos {bigButtonLeftMargin + bigButtonWidth - smallButtonWidth - smallButtonRightMargin};
    float yMargin {Constants::YUnit * 2};

    // primeira linha de botoes
    float firstRowHeight {heightFromWidth(assets.buttons[MMButtons::NewGameTex].normal, bigButtonWidth)};
    float initYPos {Constants::YUnit * 40};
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

void processMainMenu(Game& game){
    Button* buttons {game.buttons.mainMenuButtons};

    updateButtons(buttons, MMButtons::Count);

    if (buttons[MMButtons::NewGame].isClicked()){
        game.gameState = GameState::InGame;
        game.gameData.currentScreen = GameplayState::MainScreen;
        initializeGameplayStructs(game.gameData);
    }
    if (buttons[MMButtons::Options].isClicked()){
        game.gameState = GameState::Options;
    }
    if (buttons[MMButtons::HowToPlay].isClicked()){
        game.gameState = GameState::HowToPlay;
    }
    if (buttons[MMButtons::History].isClicked()){
        game.gameState = GameState::History;
        sortHistory(game.history, game.logFile);
        game.history.start = 0; // inicia a ler os nomes do 0
    }
    if (buttons[MMButtons::Credits].isClicked()){
        game.gameState = GameState::Credits;
    }
    if (buttons[MMButtons::Exit].isClicked()){
        game.exitGame = true;
    }
}

/* Funções gráficas */
void initializeMainMenuAssets(MainMenuAssets& assets){
    std::string path {"../assets/main_menu_assets/sprites/"};

    assets.title = LoadTexture((path + "Title.png").c_str());

    assets.buttons[MMButtons::NewGameTex].normal = LoadTexture((path + "New_game.png").c_str());
    assets.buttons[MMButtons::NewGameTex].hovered = LoadTexture((path + "Hovered_new_game.png").c_str());
    assets.buttons[MMButtons::OptionsTex].normal = LoadTexture((path + "Options.png").c_str());
    assets.buttons[MMButtons::OptionsTex].hovered = LoadTexture((path + "Hovered_options.png").c_str());
    assets.buttons[MMButtons::HowToPlayTex].normal = LoadTexture((path + "How_to_play.png").c_str());
    assets.buttons[MMButtons::HowToPlayTex].hovered = LoadTexture((path + "Hovered_how_to_play.png").c_str());
    assets.buttons[MMButtons::HistoryTex].normal = LoadTexture((path + "History.png").c_str());
    assets.buttons[MMButtons::HistoryTex].hovered = LoadTexture((path + "Hovered_history.png").c_str());
    assets.buttons[MMButtons::CreditsTex].normal = LoadTexture((path + "Credits.png").c_str());
    assets.buttons[MMButtons::CreditsTex].hovered = LoadTexture((path + "Hovered_credits.png").c_str());
    assets.buttons[MMButtons::ExitTex].normal = LoadTexture((path + "Exit.png").c_str());
    assets.buttons[MMButtons::ExitTex].hovered = LoadTexture((path + "Hovered_exit.png").c_str());
}

void drawMainMenu(const Game& game){
    const MainMenuAssets& assets {game.assets.mainMenuAssets};
    Texture2D background {game.assets.generalAssets.menuBackground};

    drawTexture(background, {0, 0, Constants::ScreenWidth, Constants::ScreenHeight}, false);

    drawTitle(assets.title);

    // basicamente eu transformo os indices Id (nome) em indices de textura, então ids diferentes podem ter mesma textura
    // tem que ficar na mesma ordem que o enum Id
    // a tabela é estatica para que não seja criada a cada frame
    static constexpr int texOf[] {
        MMButtons::NewGameTex,   // Id NewGame
        MMButtons::OptionsTex,   // Id Options
        MMButtons::HowToPlayTex, // Id HowToPlay
        MMButtons::HistoryTex,   // Id History
        MMButtons::CreditsTex,   // Id Credits
        MMButtons::ExitTex       // Id Exit
    };
    drawButtons(game.buttons.mainMenuButtons, game.assets.mainMenuAssets.buttons, texOf, MMButtons::Count);
}

void unloadMainMenuAssets(MainMenuAssets& assets){
    UnloadTexture(assets.title);

    for (int i {0} ; i < MMButtons::CountTex ; ++i){
        UnloadTexture(assets.buttons[i].normal);
        UnloadTexture(assets.buttons[i].hovered);
    }
}

/* Funções gráficas auxiliares */
void drawTitle(Texture2D titleTex){
    constexpr float period {5.3f};                  // segundos por ciclo (o seu atual dura ~5,3 s a 60 FPS)
    constexpr float maxAngle {4.0f};                // graus
    const float maxGrow {Constants::YUnit * 2.4f};  // equivale aos ±16 px, mas escala com a tela

    const float s = std::sin(2.0f * PI * (float)GetTime() / period);   // varia de -1 a 1

    const float height = Constants::YUnit * 30 + maxGrow * s;
    const float width  = widthFromHeight(titleTex, height);

    Rectangle dest {Constants::XUnit * 25, Constants::YUnit * 20, width, height};
    Vector2 origin {width / 2.0f, height / 2.0f};
    DrawTexturePro(titleTex, {0.0f, 0.0f, (float)titleTex.width, (float)titleTex.height}, dest, origin, (-maxAngle * s), WHITE);
}