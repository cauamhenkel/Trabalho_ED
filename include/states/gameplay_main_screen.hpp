#ifndef GAMEPLAY_MAIN_SCREEN_HPP
#define GAMEPLAY_MAIN_SCREEN_HPP

#include "gamedata.hpp"
#include "burgers_and_assorted.hpp"

/* Funções lógicas */
void initializeBreads(Button buttons[], GameplayAssets& assets);
void initializeBottles(Button buttons[], GameplayAssets& assets);
void initializeCounterTops(Button buttons[], GameplayAssets& assets);
void initializeDeliverBells(Button buttons[], GameplayAssets& assets);
void initializePerishablePiles(Button buttons[], GameplayAssets& assets);
void initializePlates(Button buttons[], GameplayAssets& assets);
void initializeTrash(Button& button, GameplayAssets& assets);

void processMainScreen(Game& game);
void updateMainScreenButtons(GameplayButtons& buttons);

void processBreads(Game& game);
void processBottles(Game& game);
void processCounterTops(Game& game);
void processDeliverBells(Game& game);
void processPerishables(Game& game);
void processPlates(Game& game);
void processTrash(Game& game);

/* Funções gráficas */
void drawMainScreen(const Game& game);

void drawBackground(const Game& game);
void drawWallBackground(const Game& game);
void drawClients(const Game& game);
void drawCounter(const Game& game);

void drawBreads(const Game& game);
void drawBottles(const Game& game);
void drawBurgers(const Game& game);
void drawCounterTops(const Game& game);
void drawDeliverBells(const Game& game);
void drawPerishables(const Game& game);
void drawTrash(const Game& game);

/* Funções auxliares lógicas */
bool isUnlimited(int counterTop);
IngredientState getNewState(const Ingredient& ing);
int getRemainingTurns(const Ingredient& ing);
int getTurnsForPerishablePiles(const char ing);
int getRemaingCuts(const Ingredient& ing);

/* Funções auxiliares gráficas */
void drawBurger(const Hamburger& burger, const Texture2D textures[], const IngResize resizes[], float width, float initPosY, float center);
void drawOrder(const std::string_view order, const Texture2D textures[], const IngResize resizes[], float width, float initPosY, float center);

#endif