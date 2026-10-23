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

    assets.newGame.normal = LoadTexture((path + "New_game.png").c_str());
    assets.newGame.hovered = LoadTexture((path + "Hovered_new_game.png").c_str());
    assets.options.normal = LoadTexture((path + "Options.png").c_str());
    assets.options.hovered = LoadTexture((path + "Hovered_options.png").c_str());
    assets.howToPlay.normal = LoadTexture((path + "How_to_play.png").c_str());
    assets.howToPlay.hovered = LoadTexture((path + "Hovered_how_to_play.png").c_str());
    assets.history.normal = LoadTexture((path + "History.png").c_str());
    assets.history.hovered = LoadTexture((path + "Hovered_history.png").c_str());
    assets.credits.normal = LoadTexture((path + "Credits.png").c_str());
    assets.credits.hovered = LoadTexture((path + "Hovered_credits.png").c_str());
    assets.exit.normal = LoadTexture((path + "Exit.png").c_str());
    assets.exit.hovered = LoadTexture((path + "Hovered_exit.png").c_str());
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
    
    const MainMenuButtons& gButtons {game.buttons.mainMenuButtons};
    const Button* const buttons[] = {
        &gButtons.newGame,
        &gButtons.options,
        &gButtons.howToPlay,
        &gButtons.history,
        &gButtons.credits,
        &gButtons.exit
    };

    const MainMenuAssets& gAssets {game.assets.mainMenuAssets};
    const ButtonTextures* const textures[] = {
        &gAssets.newGame,
        &gAssets.options,
        &gAssets.howToPlay,
        &gAssets.history,
        &gAssets.credits,
        &gAssets.exit
    };

    for (int i {0} ; i < std::size(buttons) ; ++i){
        const Texture2D tex {buttons[i]->hovered ? textures[i]->hovered : textures[i]->normal};
        drawTexture(tex, buttons[i]->bounds);
    }
}

void drawPausedMenu(const Game& game){
    const PausedMenuButtons& pausedMenu = game.buttons.pausedMenuButtons;
    const GeneralAssets& assets = game.assets.generalAssets;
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

    UnloadTexture(assets.newGame.normal);
    UnloadTexture(assets.newGame.hovered);
    UnloadTexture(assets.options.normal);
    UnloadTexture(assets.options.hovered);
    UnloadTexture(assets.howToPlay.normal);
    UnloadTexture(assets.howToPlay.hovered);
    UnloadTexture(assets.history.normal);
    UnloadTexture(assets.history.hovered);
    UnloadTexture(assets.credits.normal);
    UnloadTexture(assets.credits.hovered);
    UnloadTexture(assets.exit.normal);
    UnloadTexture(assets.exit.hovered);
}

void unloadGameplayAssets(GameplayAssets& assets){
    
}

/* Funções auxiliares */
void drawTexture(Texture2D tex, Rectangle dest){
    DrawTexturePro(tex, {0.0f, 0.0f, (float)tex.width, (float)tex.height}, dest, {0.0f, 0.0f}, 0.0f, WHITE);
}