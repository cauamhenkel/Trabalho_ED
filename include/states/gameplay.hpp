#ifndef GAMEPLAY_HPP
#define GAMEPLAY_HPP

#include "gamedata.hpp"

/* Funções lógicas */
void initializeGameplayButtons(GameplayButtons& buttons, GameplayAssets& assets);
void initializePlates(Button buttons[], GameplayAssets& assets);
void initializeCounterTops(Button buttons[], GameplayAssets& assets);

void processGameplay(Game& game);

void processMainScreen(Game& game);

void processLeftScreen(Game& game);

void processRightScreen(Game& game);

/* Funções gráficas */
void initializeGameplayAssets(GameplayAssets& assets);

void drawGameplay(const Game& game);

void drawMainScreen(const Game& game);
void drawBackground(const Game& game);
void drawPlates(const Game& game);
void drawCounterTops(const Game& game);

void drawLeftScreen(const Game& game);

void drawRightScreen(const Game& game);

void unloadGameplayAssets(GameplayAssets& assets);

/* Funções auxliares gráficas */
void drawIngredient(const Texture2D textures[], Ingredient ing, Vector2 pos, float height);
Texture2D getIngredientTex(const Texture2D textures[], Ingredient ing);
Texture2D getCounterTopTex(const Texture2D textures[], int numElements, int id);
void drawArrow(const Texture2D tex, bool reverse);

#endif