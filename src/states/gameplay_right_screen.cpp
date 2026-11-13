#include "gameplay_right_screen.hpp"

/* Funções lógicas */
void initializeCuttingBoard(Button& button, GameplayAssets& assets){

}

void initializeKnifeHolder(Button& button, GameplayAssets& assets){
    float posX {Constants::XUnit * 29};
    float posY {Constants::YUnit * 6};
    float width {Constants::XUnit * 8};
    float height {Constants::YUnit * 18};

    button.bounds = {posX, posY, width, height};
}

void processRightScreen(Game& game){
    updateRightScreenButtons(game.buttons.gameplayButtons);
    // testa para mudar de tela
    Vector2 mousePos {GetMousePosition()};
    if (mousePos.x < Constants::XUnit * 5 && mousePos.y < Constants::ScreenHeight /2.0f && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        game.gameData.currentScreen = GameplayState::MainScreen;
        return; // o clique já foi usado para trocar de tela, não pode também clicar em um botão
    }

    processCuttingBoard(game);
    processKnifeHolder(game);
}

void updateRightScreenButtons(GameplayButtons& buttons){
    buttons.cuttingBoard.update();
    buttons.knifeHolder.update();
}

void processCuttingBoard(Game& game){
    
}

void processKnifeHolder(Game& game){
    Button& button {game.buttons.gameplayButtons.knifeHolder};
    HandTool& tool {game.gameData.tool};

    if (tool == HandTool::Hand && button.isClicked()){
        tool = HandTool::Knife;
    }
    else if (tool == HandTool::Knife && button.isClicked()){
        tool = HandTool::Hand;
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

    drawCuttingBoard(game);
    drawKnifeHolder(game);
}

void drawCuttingBoard(const Game& game){

}

void drawKnifeHolder(const Game& game){
    Rectangle bounds {game.buttons.gameplayButtons.knifeHolder.bounds};
    DrawRectangle(bounds.x, bounds.y, bounds.width, bounds.height, BLUE);
}