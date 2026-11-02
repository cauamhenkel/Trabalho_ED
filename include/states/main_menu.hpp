#ifndef MAIN_MENU_HPP
#define MAIN_MENU_HPP

#include "gamedata.hpp"
#include "gameplay.hpp"
#include "history.hpp"

/* Funções lógicas */
void initializeMainMenuButtons(Button buttons[], MainMenuAssets& assets);
void processMainMenu(Game& game);

/* Funções gráficas */
void initializeMainMenuAssets(MainMenuAssets& assets);
void drawMainMenu(const Game& game);
void unloadMainMenuAssets(MainMenuAssets& assets);

/* Funções gráficas auxiliares */
void drawTitle(Texture2D titleTex);

#endif