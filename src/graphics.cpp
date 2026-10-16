#include "graphics.hpp"

void initializeAssets(Assets& assets){
    initializeGeneralAssets(assets.generalAssets);
    initializeMainMenuAssets(assets.mainMenuAssets);
    initializeGameplayAssets(assets.gameplayAssets);
}

void initializeGeneralAssets(GeneralAssets& assets){
    assets.cursor = loadTextureResizedByHeight(Constants::CursorHeight, "../assets/general_assets/sprites/Cursor.png");
    assets.button = loadTextureResizedByHeight(Formatting::ButtonHeight, "../assets/general_assets/sprites/Button.png");
    assets.hoveredButton = loadTextureResizedByHeight(Formatting::ButtonHeight, "../assets/general_assets/sprites/Hovered_button.png");
}

void initializeMainMenuAssets(MainMenuAssets& assets){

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
    DrawTexture(assets.cursor, pos.x, pos.y, WHITE);
}

void drawGameplay(const Game& game){

}

void drawMainMenu(const Game& game){
    const MainMenuButtons& menu = game.buttons.mainMenuButtons;
    const GeneralAssets& assets = game.assets.generalAssets;

    drawButton(menu.newGame, assets);
    drawButton(menu.howToPlay, assets);
    drawButton(menu.history, assets);
    drawButton(menu.options, assets);
    drawButton(menu.credits, assets);
    drawButton(menu.exit, assets);
}

void drawPausedMenu(const Game& game){
    const PausedMenuButtons& pausedMenu = game.buttons.pausedMenuButtons;
    const GeneralAssets& assets = game.assets.generalAssets;

    drawButton(pausedMenu.returnToGame, assets);
    drawButton(pausedMenu.returnToMenu, assets);
    drawButton(pausedMenu.exit, assets);
}

void unloadAssets(Assets& assets){
    unloadGeneralAssets(assets.generalAssets);
    unloadMainMenuAssets(assets.mainMenuAssets);
    unloadGameplayAssets(assets.gameplayAssets);
}

void unloadGeneralAssets(GeneralAssets& assets){
    UnloadTexture(assets.button);
    UnloadTexture(assets.hoveredButton);
}

void unloadMainMenuAssets(MainMenuAssets& assets){

}

void unloadGameplayAssets(GameplayAssets& assets){
    
}

void drawButton(const Button& button, const GeneralAssets& assets){
    const Texture2D& image = button.hovered ? assets.hoveredButton : assets.button;
    DrawTexture(image, (int)button.bounds.x, (int)button.bounds.y, WHITE);

    if(!button.text.empty()){
        const int fontSize {Formatting::ButtonFontSize};
        int textWidth = MeasureText(button.text.c_str(), fontSize);

        // centraliza o texto dentro do botão
        int textX = (int)(button.bounds.x + (button.bounds.width  - textWidth) / 2.0f);
        int textY = (int)(button.bounds.y + (button.bounds.height - fontSize)  / 2.0f);

        DrawText(button.text.c_str(), textX, textY, fontSize, BLACK);
    }
}

Texture2D loadTextureResizedByHeight(int height, const char* path){
    Image img = LoadImage(path);
    int width = (int)((float)img.width * height / img.height + 0.5f);  // arredonda
    ImageResize(&img, width, height);
    Texture2D texture = LoadTextureFromImage(img);
    UnloadImage(img);
    return texture;
}

Texture2D loadTextureResizedByWidth(int width, const char* path){
    Image img = LoadImage(path);
    int height = (int)((float)img.height * width / img.width + 0.5f);  // arredonda
    ImageResize(&img, width, height);
    Texture2D texture = LoadTextureFromImage(img);
    UnloadImage(img);
    return texture;
}
