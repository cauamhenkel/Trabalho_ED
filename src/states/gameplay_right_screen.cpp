#include "gameplay_right_screen.hpp"

/* Funções lógicas */
void processRightScreen(Game& game){
    // testa para mudar de tela
    if (GetMousePosition().x < Constants::xUnit * 5 && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        game.gameData.currentScreen = GameplayState::MainScreen;
    }
}

/* Funções gráficas */
void drawRightScreen(const Game& game){
    // desenha a seta para mudar de tela
    if (GetMousePosition().x < Constants::xUnit * 5){
        drawArrow(game.assets.gameplayAssets.arrow, false);
    }
}