#ifndef GAME_HPP
#define GAME_HPP

#include "avl.hpp"
#include "common.hpp"

void initializeGame(Game& game, char* fileNames[]);

void processMenus(Game& game);
void processGame(Game& game);

#endif
