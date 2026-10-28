#ifndef GAMEPLAY_HPP
#define GAMEPLAY_HPP

#include "gamedata.hpp"

/* Funções lógicas */
void initializeGameplayButtons(Button buttons[], GameplayAssets& assets);
void processGameplay(Game& game);

/* Funções gráficas */
void initializeGameplayAssets(GameplayAssets& assets);
void drawGameplay(const Game& game);
void unloadGameplayAssets(GameplayAssets& assets);

#endif