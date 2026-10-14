#ifndef GRAPHICS_HPP
#define GRAPHICS_HPP

#include "common.hpp"

void initializeAssets(Assets& assets);
void initializeMainMenuAssets(AssetsMainMenu& assets);
void initializeGameplayAssets(AssetsGameplay& assets);

void drawGame(const Game& game);
void drawMainMenu(const Game& game);
void drawGameplay(const Game& game);

void unloadAssets(Assets& assets);
void unloadMainMenuAssets(AssetsMainMenu& assets);
void unloadGameplayAssets(AssetsGameplay& assets);

/* Funções auxiliares */
Texture2D loadTextureResizedByWidth(int width, const char* path);

#endif