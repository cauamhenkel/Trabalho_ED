#ifndef HOW_TO_PLAY_HPP
#define HOW_TO_PLAY_HPP

#include "gamedata.hpp"

/* Funções lógicas */
void initializeHowToPlayButtons(Button& button, HowToPlayAssets& assets);
void processHowToPlay(Game& game);

/* Funções gráficas */
void initializeHowToPlayAssets(HowToPlayAssets& assets);
void drawHowToPlay(const Game& game);
void unloadHowToPlayAssets(HowToPlayAssets& assets);

#endif