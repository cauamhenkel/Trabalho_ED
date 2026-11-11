#ifndef GAMEPLAY_HPP
#define GAMEPLAY_HPP

#include "gameplay_left_screen.hpp"
#include "gameplay_main_screen.hpp"
#include "gameplay_right_screen.hpp"

/* Funções lógicas */
void initializeGameplayButtons(GameplayButtons& buttons, GameplayAssets& assets);

void initializeGameplayStructs(GameData& gameData, std::ofstream& logFile);

void processGameplay(Game& game);
void passTurn(Game& game);

/* Funções gráficas */
void initializeGameplayAssets(GameplayAssets& assets);

void drawGameplay(const Game& game);
void drawIngredientOnHand(const Game& game);
void drawHud(const Game& game);

void unloadGameplayAssets(GameplayAssets& assets);

#endif