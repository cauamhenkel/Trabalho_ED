#ifndef GAME_HPP
#define GAME_HPP

#include "assets.hpp"
#include "avl.hpp"
#include "buttons.hpp"
#include "common.hpp"
#include "dynamic_array.hpp"

/* Structs que compõem o jogo */
struct GameData{
    Orders orders {};
    History history {};
};

struct GameButtons{
    Button gameplayButtons[GPButtons::Count] {};
    Button mainMenuButtons[MMButtons::Count] {};
    Button pausedMenuButtons[PMButtons::Count] {};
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
void initializeGameplayButtons(Button buttons[], GameplayAssets& assets);
void initializeMainMenuButtons(Button buttons[], MainMenuAssets& assets);
void initializePauseMenuButtons(Button buttons[], PausedMenuAssets& assets);

void readOrders(Orders& orders, char* filename);
void readHistory(History& history, char* filename);

/* Processamento da lógica do jogo */
void processGame(Game& game);

void processGameplay(Game& game);

void processMainMenu(Game& game);

void processPausedMenu(Game& game);

/* Destruição das variáveis */
void destroyGame(Game& game);

/* Funções auxiliares */
void updateButtons(Button* buttons, int count);

float widthFromHeight(Texture2D tex, float height);
float heightFromWidth(Texture2D tex, float width);

#endif
