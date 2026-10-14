#ifndef GAME_HPP
#define GAME_HPP

#include "avl.hpp"
#include "common.hpp"

/* Structs que compõem o jogo */
struct GameData{
    NodeAvl* orders {};
};

struct Enums{
    GameState gameState {GameState::MainMenu};
    MainMenuSelection mainMenuSelection {MainMenuSelection::None};
};

/* Structs para botões */

struct MainMenuButtons{
    
};

struct GameButtons{
    MainMenuButtons mainMenuButtons {};
};

/* Structs para assets */
struct AssetsMainMenu{

};

struct AssetsGameplay{
    Texture2D topBread {};
    Texture2D bottomBread {};
    Texture2D ketchup {};
    Texture2D mustard {};
    Texture2D pickles {};
    Texture2D lettuce {};
    Texture2D swissCheese {};
    Texture2D cheddarCheese {};
    Texture2D onion {};
    Texture2D tomato {};
    Texture2D cookedHamburguerMeat {};
    Texture2D rawHamburguerMeat {};
    Texture2D friedEgg {};
    Texture2D bacon {};
};

struct Assets{
    AssetsMainMenu assetsMainMenu {};
    AssetsGameplay assetsGameplay {};
};

// struct que contem todos os dados. Precisa ter todos os .hpp como include para funcionar
struct Game{
    GameData gameData {};
    Enums enums {};
    GameButtons buttons {};
    Assets assets {};
    bool exitGame {false};
};

void initializeGame(Game& game, char* filenames[]);
void readOrders(NodeAvl*& avl, char* filename);

void processGame(Game& game);

void processGameplay(Game& game);
void processMainMenu(Game& game);

void destroyVariables(Game& game);

#endif
