#include "gameplay_left_screen.hpp"

/* Funções lógicas */
void processLeftScreen(Game& game){
    // testa para mudar de tela
    if (GetMousePosition().x > Constants::xUnit * 95 && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        game.gameData.currentScreen = GameplayState::MainScreen;
    }
}

/* Funções gráficas */
void drawLeftScreen(const Game& game){
    // desenha a seta para mudar de tela
    if (GetMousePosition().x > Constants::xUnit * 95){
        drawArrow(game.assets.gameplayAssets.arrow, true);
    }
}