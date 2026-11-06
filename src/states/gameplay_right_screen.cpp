#include "gameplay_right_screen.hpp"

/* Funções lógicas */
void processRightScreen(Game& game){
    // testa para mudar de tela
    Vector2 mousePos {GetMousePosition()};
    if (mousePos.x < Constants::XUnit * 5 && mousePos.y < Constants::ScreenHeight /2.0f && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        game.gameData.currentScreen = GameplayState::MainScreen;
        return; // o clique já foi usado para trocar de tela, não pode também clicar em um botão
    }
}

/* Funções gráficas */
void drawRightScreen(const Game& game){
    drawCounter(game);
    // desenha a seta para mudar de tela
    Vector2 mousePos {GetMousePosition()};
    if (mousePos.x < Constants::XUnit * 5 && mousePos.y < Constants::ScreenHeight /2.0f){
        drawArrow(game.assets.gameplayAssets.arrow, false);
    }
}