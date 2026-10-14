#include "graphics.hpp"

void initializeAssets(Assets& assets){
    initializeMainMenuAssets(assets.assetsMainMenu);
    initializeGameplayAssets(assets.assetsGameplay);
}

void initializeMainMenuAssets(AssetsMainMenu& assets){

}

void initializeGameplayAssets(AssetsGameplay& assets){
    assets.cookedHamburguerMeat = loadTextureResizedByWidth(80, "../assets/gameplay_assets/sprites/Cooked_meat.png");
}

void drawGame(const Game& game){
    BeginDrawing();
    // mudar isso aqui depois
    ClearBackground(RAYWHITE);

    switch(game.enums.gameState){
    case GameState::InGame:

        break;
    case GameState::MainMenu:
        drawMainMenu(game);
        break;
    case GameState::PauseMenu:

        break;
    // etc...
    }

    EndDrawing();
}

void drawMainMenu(const Game& game){
    // por enquanto é só teste
    DrawTexture(game.assets.assetsGameplay.cookedHamburguerMeat, 250, 250, WHITE);
}

void drawGameplay(const Game& game){

}

void unloadAssets(Assets& assets){
    unloadMainMenuAssets(assets.assetsMainMenu);
    unloadGameplayAssets(assets.assetsGameplay);
}

void unloadMainMenuAssets(AssetsMainMenu& assets){

}

void unloadGameplayAssets(AssetsGameplay& assets){
    UnloadTexture(assets.cookedHamburguerMeat);
}


Texture2D loadTextureResizedByWidth(int width, const char* path){
    Image img = LoadImage(path);
    int height = (int)((float)img.height * width / img.width + 0.5f);  // arredonda
    ImageResize(&img, width, height);
    Texture2D texture = LoadTextureFromImage(img);
    UnloadImage(img);
    return texture;
}
