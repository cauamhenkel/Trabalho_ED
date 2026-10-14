#ifndef GAME_HPP
#define GAME_HPP

#include "avl.hpp"
#include "common.hpp"

struct GameData{
    NodeAvl* orders {};
};

// struct que contem todos os dados. Precisa ter todos os .hpp como include para funcionar
struct Game{
    Enums enums {};
    Assets assets {};
    GameData gameData {};
    bool exitGame {false};
};

void initializeGame(Game& game, char* filenames[]);
void readOrders(NodeAvl*& avl, char* filename);

void processMenus(Game& game);
void processGame(Game& game);

void destroyVariables(Game& game);

#endif
