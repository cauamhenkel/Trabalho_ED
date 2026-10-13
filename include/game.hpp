#ifndef GAME_HPP
#define GAME_HPP

#include "common.hpp"
#include "avl.hpp"

void initializeGame(Game& game, char* filenames[]);
void readOrders(NodeAvl*& avl, char* filename);

void destroyVariables(Game& game);

void processMenus(Game& game);
void processGame(Game& game);


#endif
