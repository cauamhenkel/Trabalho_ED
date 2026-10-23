#include "graphics.hpp"

void initializeAssets(Assets& assets){
    initializeGeneralAssets(assets.generalAssets);
    initializeMainMenuAssets(assets.mainMenuAssets);
    initializeGameplayAssets(assets.gameplayAssets);
}

void initializeGeneralAssets(GeneralAssets& assets){
    std::string path {"../assets/general_assets/sprites/"};
    assets.cursor = LoadTexture((path + "Cursor.png").c_str());
}

void initializeMainMenuAssets(MainMenuAssets& assets){
    std::string path {"../assets/main_menu_assets/sprites/"};

    assets.title = LoadTexture((path + "Title.png").c_str());
    assets.background = LoadTexture((path + "Main_menu_background.png").c_str());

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

void initializeGameplayAssets(GameplayAssets& assets){

}

void drawGame(const Game& game){
    BeginDrawing();
    // mudar isso aqui depois
    ClearBackground(RAYWHITE);

    switch(game.gameState){
    case GameState::InGame:
        drawGameplay(game);
        break;
    case GameState::MainMenu:
        drawMainMenu(game);
        break;
    case GameState::PauseMenu:
        drawPausedMenu(game);
        break;
    // etc...
    }

    drawCursor(game.assets.generalAssets);
    EndDrawing();
}

void drawCursor(const GeneralAssets& assets){
    Vector2 pos {GetMousePosition()};
    const Texture2D& tex = assets.cursor;
    const float height = (float)Constants::yUnit * 4;
    const float width = widthFromHeight(tex, height);

    Rectangle dest {pos.x, pos.y, width, height};

    drawTexture(tex, dest);
}

void drawGameplay(const Game& game){

}

void drawMainMenu(const Game& game){
    const MainMenuAssets& assets {game.assets.mainMenuAssets};

    const Texture2D& background {assets.background};
    drawTexture(background, {0, 0, Constants::ScreenWidth, Constants::ScreenHeight});

    const Texture2D title {assets.title};
    Rectangle dest {Constants::xUnit * 5, Constants::yUnit * 5, (float)widthFromHeight(title, Constants::yUnit * 30), (float)Constants::yUnit * 30};
    drawTexture(title, dest);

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

void drawPausedMenu(const Game& game){
}

void unloadAssets(Assets& assets){
    unloadGeneralAssets(assets.generalAssets);
    unloadMainMenuAssets(assets.mainMenuAssets);
    unloadGameplayAssets(assets.gameplayAssets);
}

void unloadGeneralAssets(GeneralAssets& assets){
    UnloadTexture(assets.cursor);
}

void unloadMainMenuAssets(MainMenuAssets& assets){
    UnloadTexture(assets.title);
    UnloadTexture(assets.background);

    for (int i {0} ; i < MMButtons::CountTex ; ++i){
        UnloadTexture(assets.buttons[i].normal);
        UnloadTexture(assets.buttons[i].hovered);
    }
}

void unloadGameplayAssets(GameplayAssets& assets){
    
}

/* Funções auxiliares */
void drawTexture(Texture2D tex, Rectangle dest){
    DrawTexturePro(tex, {0.0f, 0.0f, (float)tex.width, (float)tex.height}, dest, {0.0f, 0.0f}, 0.0f, WHITE);
}

void drawButtons(const Button* buttons, const ButtonTextures* texs, const int* texOf, int count){
    // Basicamente essa função precisa receber um vetor que transforma um indice Id em um indice Tex, ambos geralmente vindo do mesmo namespace
    // Isso é feito para que Ids diferentes possam ter a mesma textura e ambos os vetores possam ter tamanhos diferentes 
    // Tambem é feito para poder dar nomes diferentes para cada botao/textura
    for (int i {0} ; i < count ; ++i){
        const ButtonTextures& t = texs[texOf[i]];
        drawTexture(buttons[i].hovered ? t.hovered : t.normal, buttons[i].bounds);
    }
}
