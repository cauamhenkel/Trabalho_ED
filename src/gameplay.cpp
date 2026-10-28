#include "gameplay.hpp"

/* Funções lógicas */
void initializeGameplayButtons(Button buttons[], GameplayAssets& assets){

}

void processGameplay(Game& game){
    if (IsKeyPressed(KEY_TAB)){
        game.gameState = GameState::PauseMenu;
    }
}

/* Funções gráficas */
void initializeGameplayAssets(GameplayAssets& assets){

}

void drawGameplay(const Game& game){

}

void unloadGameplayAssets(GameplayAssets& assets){
    
}