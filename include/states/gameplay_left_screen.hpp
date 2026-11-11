#ifndef GAMEPLAY_LEFT_SCREEN_HPP
#define GAMEPLAY_LEFT_SCREEN_HPP

#include "gamedata.hpp"
#include "gameplay_main_screen.hpp"

/* Funções lógicas */
void initializeFridge(Button buttons[], GameplayAssets& assets);
void initializeGriddle(Button buttons[], GameplayAssets& assets);
void initializeSpatulaHolder(Button& button, GameplayAssets& assets);

void processLeftScreen(Game& game);
void updateLeftScreenButtons(GameplayButtons& buttons);

void processFridge(Game& game);
void processGriddle(Game& game);
void processSpatulaHolder(Game& game);

/* Funções gráficas */
void drawLeftScreen(const Game& game);

void drawFridge(const Game& game);
void drawGriddle(const Game& game);
void drawSpatulaHolder(const Game& game);

#endif