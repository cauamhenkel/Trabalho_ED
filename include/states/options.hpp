#ifndef OPTIONS_HPP
#define OPTIONS_HPP

#include "gamedata.hpp"

/* Funções lógicas */
void initializeOptionsButtons(Button& button, OptionsAssets& assets);
void processOptions(Game& game);

/* Funções gráficas */
void initializeOptionsAssets(OptionsAssets& assets);
void drawOptions(const Game& game);
void unloadOptionsAssets(OptionsAssets& assets);

#endif