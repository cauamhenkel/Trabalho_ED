#include "gameplay_left_screen.hpp"

/* Funções lógicas */
void initializeGriddle(Button buttons[], GameplayAssets& assets){
    
}

void processLeftScreen(Game& game){
    updateLeftScreenButtons(game.buttons.gameplayButtons);
    // testa para mudar de tela
    Vector2 mousePos {GetMousePosition()};
    if (mousePos.x > Constants::XUnit * 95 && mousePos.y < Constants::ScreenHeight /2.0f && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        game.gameData.currentScreen = GameplayState::MainScreen;
        return; // o clique já foi usado para trocar de tela, não pode também clicar em um botão
    }

    processGriddle(game);
}
void updateLeftScreenButtons(GameplayButtons& buttons){
    updateButtons(buttons.griddle, Constants::GriddleSlots);
}

void processGriddle(Game& game){

}

/* Funções gráficas */
void drawLeftScreen(const Game& game){
    drawCounter(game);
    // desenha a seta para mudar de tela
    Vector2 mousePos {GetMousePosition()};
    if (mousePos.x > Constants::XUnit * 95 && mousePos.y < Constants::ScreenHeight /2.0f){
        drawArrow(game.assets.gameplayAssets.arrow, true);
    }

    drawGriddle(game);
}

void drawGriddle(const Game& game){
    
}