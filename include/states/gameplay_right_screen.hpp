#ifndef GAMEPLAY_RIGHT_SCREEN_HPP
#define GAMEPLAY_RIGHT_SCREEN_HPP

#include "gamedata.hpp"
#include "gameplay_main_screen.hpp"

/* Funções lógicas */
void initializeCuttingBoard(Button& button, GameplayAssets& assets);
void initializeKnifeHolder(Button& button, GameplayAssets& assets);

void processRightScreen(Game& game);
void updateRightScreenButtons(GameplayButtons& buttons);

void processCuttingBoard(Game& game);
void processKnifeHolder(Game& game);

/* Funções gráficas */
void drawRightScreen(const Game& game);

void drawCuttingBoard(const Game& game);
void drawKnifeHolder(const Game& game);

#endif