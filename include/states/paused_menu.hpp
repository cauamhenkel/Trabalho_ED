#ifndef PAUSED_MENU_HPP
#define PAUSED_MENU_HPP

#include "gamedata.hpp"

/* Funções lógicas */
void initializePauseMenuButtons(Button buttons[], PausedMenuAssets& assets);
void processPausedMenu(Game& game);

/* Funções gráficas */
void initializePausedMenuAssets(PausedMenuAssets& assets);
void drawPausedMenu(const Game& game);
void unloadPausedMenuAssets(PausedMenuAssets& assets);

#endif