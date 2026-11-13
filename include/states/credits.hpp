#ifndef CREDITS_HPP
#define CREDITS_HPP

#include "gamedata.hpp"

/* Funções lógicas */
void initializeCreditsButtons(Button& button, CreditsAssets& assets);
void processCredits(Game& game);

/* Funções gráficas */
void initializeCreditsAssets(CreditsAssets& assets);
void drawCredits(const Game& game);
void unloadCreditsAssets(CreditsAssets& assets);

#endif