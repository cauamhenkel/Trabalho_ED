#include "graphics.hpp"

void initializeAssets(Assets& assets){
    initializeGeneralAssets(assets.generalAssets);
    initializeMainMenuAssets(assets.mainMenuAssets);
    initializeGameplayAssets(assets.gameplayAssets);
    initializePausedMenuAssets(assets.pausedMenuAssets);
    initializeHistoryAssets(assets.historyAssets);
}

void initializeGeneralAssets(GeneralAssets& assets){
    std::string path {"../assets/general_assets/sprites/"};
    
    assets.cursor = LoadTexture((path + "Cursor.png").c_str());
    assets.menuBackground = LoadTexture((path + "Menu_background.png").c_str());
    assets.title = LoadTexture((path + "Title.png").c_str());

    assets.font = LoadFont("../assets/general_assets/Itim_Regular.ttf");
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
    case GameState::History:
        drawHistory(game);
        break;
        // fazer os outros...
    }

    drawCursor(game.assets.generalAssets);
    EndDrawing();
}

void drawCursor(const GeneralAssets& assets){
    Vector2 pos {GetMousePosition()};
    const Texture2D& tex = assets.cursor;
    const float height = (float)Constants::YUnit * 4;
    const float width = widthFromHeight(tex, height);

    Rectangle dest {pos.x, pos.y, width, height};

    drawTexture(tex, dest, false);
}

void unloadAssets(Assets& assets){
    unloadGeneralAssets(assets.generalAssets);
    unloadMainMenuAssets(assets.mainMenuAssets);
    unloadGameplayAssets(assets.gameplayAssets);
    unloadPausedMenuAssets(assets.pausedMenuAssets);
    unloadHistoryAssets(assets.historyAssets);
}

void unloadGeneralAssets(GeneralAssets& assets){
    UnloadTexture(assets.cursor);
    UnloadTexture(assets.menuBackground);
    UnloadTexture(assets.title);

    UnloadFont(assets.font);
}
