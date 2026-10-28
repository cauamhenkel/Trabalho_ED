#include "paused_menu.hpp"

/* Funções lógicas */
void initializePauseMenuButtons(Button buttons[], PausedMenuAssets& assets){
    
}

void processPausedMenu(Game& game){
    Button* buttons {game.buttons.pausedMenuButtons};

    updateButtons(buttons, PMButtons::Count);

    if (buttons[PMButtons::ReturnToGame].isClicked()){
        game.gameState = GameState::InGame;
    }
    if (buttons[PMButtons::ReturnToMenu].isClicked()){
        game.gameState = GameState::MainMenu;
    }
    if (buttons[PMButtons::Exit].isClicked()){
        game.exitGame = true;
    }
}

/* Funções gráficas */
void initializePausedMenuAssets(PausedMenuAssets& assets){

}

void drawPausedMenu(const Game& game){

}

void unloadPausedMenuAssets(PausedMenuAssets& assets){
    
}