#include "graphics.hpp"

void initializeAssets(Assets& assets){
    initializeGeneralAssets(assets.generalAssets);
    initializeMainMenuAssets(assets.mainMenuAssets);
    initializeGameplayAssets(assets.gameplayAssets);
    initializePausedMenuAssets(assets.pausedMenuAssets);
    initializeHowToPlayAssets(assets.howToPlayAssets);
    initializeHistoryAssets(assets.historyAssets);
    initializeOptionsAssets(assets.optionsAssets);
    initializeCreditsAssets(assets.creditsAssets);
    initializePerformanceReportAssets(assets.performanceReportsAssets);
}

void initializeGeneralAssets(GeneralAssets& assets){
    std::string path {"../assets/general_assets/sprites/"};
    
    assets.menuBackground = LoadTexture((path + "Menu_background.png").c_str());
    assets.title = LoadTexture((path + "Title.png").c_str());

    assets.cursors[CursorsTex::Cursor] = LoadTexture((path + "Cursor.png").c_str());
    assets.cursors[CursorsTex::Hand] = LoadTexture((path + "Hand.png").c_str());
    assets.cursors[CursorsTex::Spatula] = LoadTexture((path + "Spatula.png").c_str());
    assets.cursors[CursorsTex::Knife] = LoadTexture((path + "Knife.png").c_str());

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
    case GameState::HowToPlay:
        drawHowToPlay(game);
        break;
    case GameState::History:
        drawHistory(game);
        break;
    case GameState::Options:
        drawOptions(game);
        break;
    case GameState::Credits:
        drawCredits(game);
        break;
    case GameState::PerformanceReport:
        drawPerformanceReport(game);
        break;
    }

    drawCursor(game.gameState, game.gameData.tool, game.assets.generalAssets);
    EndDrawing();
}

void drawCursor(const GameState& state, const HandTool& tool, const GeneralAssets& assets){
    Vector2 pos {GetMousePosition()};
    const Texture2D* texs = assets.cursors;
    Texture2D tex {};
    Rectangle dest {};
    float height = (float)Constants::YUnit * 5;
    float width {};
    if (state != GameState::InGame){
        tex = {texs[CursorsTex::Cursor]};
        width = widthFromHeight(tex, height);
    }
    else{
        switch (tool){
        case HandTool::Hand:
            tex = texs[CursorsTex::Hand];
            break;
        case HandTool::Spatula:
            tex = texs[CursorsTex::Spatula];
            break;
        case HandTool::Knife:
            tex = texs[CursorsTex::Knife];
            break;
        }
    }
    width = widthFromHeight(tex, height);
    dest = {pos.x, pos.y, width, height};
    drawTexture(tex, dest);
}

void unloadAssets(Assets& assets){
    unloadGeneralAssets(assets.generalAssets);
    unloadMainMenuAssets(assets.mainMenuAssets);
    unloadGameplayAssets(assets.gameplayAssets);
    unloadPausedMenuAssets(assets.pausedMenuAssets);
    unloadHowToPlayAssets(assets.howToPlayAssets);
    unloadHistoryAssets(assets.historyAssets);
    unloadOptionsAssets(assets.optionsAssets);
    unloadCreditsAssets(assets.creditsAssets);
    unloadPerformanceReportAssets(assets.performanceReportsAssets);
}

void unloadGeneralAssets(GeneralAssets& assets){
    UnloadTexture(assets.menuBackground);
    UnloadTexture(assets.title);

    for (int i {0} ; i < CursorsTex::Count ; ++i){
        UnloadTexture(assets.cursors[i]);
    }

    UnloadFont(assets.font);
}
