#include "gameplay_left_screen.hpp"

/* Funções lógicas */
void processLeftScreen(Game& game){
    // testa para mudar de tela
    Vector2 mousePos {GetMousePosition()};
    if (mousePos.x > Constants::XUnit * 95 && mousePos.y < Constants::ScreenHeight /2.0f && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        game.gameData.currentScreen = GameplayState::MainScreen;
    }
}

/* Funções gráficas */
void drawLeftScreen(const Game& game){
    // desenha a seta para mudar de tela
    Vector2 mousePos {GetMousePosition()};
    if (mousePos.x > Constants::XUnit * 95 && mousePos.y < Constants::ScreenHeight /2.0f){
        drawArrow(game.assets.gameplayAssets.arrow, true);
    }
}