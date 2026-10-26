#ifndef GRAPHICS_HPP
#define GRAPHICS_HPP

#include "game.hpp"

void initializeAssets(Assets& assets);
void initializeGeneralAssets(GeneralAssets& assets);
void initializeGameplayAssets(GameplayAssets& assets);
void initializeMainMenuAssets(MainMenuAssets& assets);

void drawGame(const Game& game);
void drawCursor(const GeneralAssets& assets);

void drawGameplay(const Game& game);
void drawMainMenu(const Game& game);
void drawPausedMenu(const Game& game);

void unloadAssets(Assets& assets);
void unloadGeneralAssets(GeneralAssets& assets);
void unloadGameplayAssets(GameplayAssets& assets);
void unloadMainMenuAssets(MainMenuAssets& assets);

/* Funções auxiliares */
void drawTitle(Texture2D titleTex);
void drawTexture(Texture2D tex, Rectangle dest);
void drawButtons(const Button* buttons, const ButtonTextures* texs, const int* texOf, int count);

#endif
