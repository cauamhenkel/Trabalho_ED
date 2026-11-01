#ifndef GAMEPLAY_MAIN_SCREEN_HPP
#define GAMEPLAY_MAIN_SCREEN_HPP

#include "gamedata.hpp"

/* Funções lógicas */
void processMainScreen(Game& game);
void updateMainScreenButtons(GameplayButtons& buttons);
void processCounterTops(Game& game);
void processPlates(Game& game);

/* Funções gráficas */
void initializePlates(Button buttons[], GameplayAssets& assets);
void initializeCounterTops(Button buttons[], GameplayAssets& assets);

void drawMainScreen(const Game& game);
void drawBackground(const Game& game);
void drawBurgers(const Game& game);
void drawCounterTops(const Game& game);

/* Funções auxliares lógicas */
bool isUnlimited(int counterTop);

/* Funções auxiliares gráficas */
void drawBurger(const Hamburger& burger, const Texture2D textures[], const IngResize resizes[], float width, float initPosY, float center);

#endif