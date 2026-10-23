#ifndef GAME_HPP
#define GAME_HPP

#include "avl.hpp"
#include "buttons.hpp"
#include "common.hpp"
#include "dynamic_array.hpp"

/* Structs que compõem o jogo */
struct GameData{
    Orders orders {};
    History history {};
};

/* Structs para botões */

struct MainMenuButtons{
    Button newGame {};
    Button howToPlay {};
    Button history {};
    Button options {};
    Button credits {};
    Button exit {};
};

struct PausedMenuButtons{
    Button returnToGame {};
    Button returnToMenu {};
    Button exit {};
};

struct GameButtons{
    MainMenuButtons mainMenuButtons {};
    PausedMenuButtons pausedMenuButtons {};
};

/* Structs para assets */
struct ButtonTextures{
    Texture2D normal {};
    Texture2D hovered {};
};

struct GeneralAssets{
    Texture2D cursor {};
};

struct GameplayAssets{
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
    Texture2D cookedBurgerMeat {};
    Texture2D rawBurgerMeat {};
    Texture2D friedEgg {};
    Texture2D bacon {};
};

struct MainMenuAssets{
    Texture2D background {};
    Texture2D title {};
    
    ButtonTextures newGame {};
    ButtonTextures options {};
    ButtonTextures howToPlay {};
    ButtonTextures history {};
    ButtonTextures credits {};
    ButtonTextures exit {};
};

struct PausedMenuAssets{

};

struct Assets{
    GeneralAssets generalAssets {};
    GameplayAssets gameplayAssets {};
    MainMenuAssets mainMenuAssets {};
    PausedMenuAssets pausedMenuAssets {};
};

// struct que contem todos os dados. Precisa ter todos os .hpp como include para funcionar
struct Game{
    GameData gameData {};
    GameState gameState {};
    GameButtons buttons {};
    Assets assets {};
    bool exitGame {false};
};

/* Inicialização das variáveis */
void initializeGame(Game& game, char* filenames[], std::ofstream& logFile);

void initializeButtons(GameButtons& buttons, Assets& assets);
void initializeMainMenuButtons(MainMenuButtons& buttons, MainMenuAssets& assets);
void initializePauseMenuButtons(PausedMenuButtons& buttons, PausedMenuAssets& assets);

void readOrders(Orders& orders, char* filename);
void readHistory(History& history, char* filename);

/* Processamento da lógica do jogo */
void processGame(Game& game);

void processGameplay(Game& game);

void processMainMenu(Game& game);
void updateMainMenuButtons(MainMenuButtons& buttons);

void processPausedMenu(Game& game);
void updatePausedMenuButtons(PausedMenuButtons& buttons);

/* Destruição das variáveis */
void destroyGame(Game& game);

/* Funções auxiliares */
int widthFromHeight(Texture2D tex, int height);
int heightFromWidth(Texture2D tex, int width);

#endif
