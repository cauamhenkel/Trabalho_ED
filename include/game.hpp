#ifndef GAME_HPP
#define GAME_HPP

#include "avl.hpp"
#include "buttons.hpp"
#include "common.hpp"
#include "dynamic_array.hpp"

/* Structs que compõem o jogo */
struct GameData{
    Orders orders {};
    DynamicArray history {};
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
struct GeneralAssets{
    Texture2D cursor {};
    Texture2D button {};
    Texture2D hoveredButton {};
    Font font {};
};

struct MainMenuAssets{
    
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

struct Assets{
    GeneralAssets generalAssets {};
    MainMenuAssets mainMenuAssets {};
    GameplayAssets gameplayAssets {};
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
void initializeGame(Game& game, char* filenames[], GeneralAssets& assets, std::ofstream& logFile);

void initializeButtons(GameButtons& buttons, GeneralAssets& assets);
void initializeMainMenuButtons(MainMenuButtons& buttons, GeneralAssets& assets);
void initializePauseMenuButtons(PausedMenuButtons& buttons, GeneralAssets& assets);

void readOrders(Orders& orders, char* filename);
void readHistory(DynamicArray& history, char* filename);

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
// ver ainda se vou usar todas ou se vou tirar algumas
Rectangle boundsFromWidth(float x, float y, float width, const Texture2D& image);

Rectangle mainMenuButtonsBounds(int column, int row, const Texture2D& image);
Rectangle pauseMenuButtonBounds(int row, const Texture2D& image);

#endif
