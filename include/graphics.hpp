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
void drawButton(const Button& button, const GeneralAssets& assets);

Texture2D loadTextureResizedByHeight(int height, const char* path);
Texture2D loadTextureResizedByWidth(int width, const char* path);

#endif
