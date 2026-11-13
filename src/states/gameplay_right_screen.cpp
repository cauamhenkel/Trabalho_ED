#include "gameplay_right_screen.hpp"

/* Funções lógicas */
void initializeBigCounterTops(Button buttons[], GameplayAssets& assets){
    float width {Constants::XUnit * 8};
    // a altura é reduzida por causa da parte de baixo que tem perspectiva
    float height {heightFromWidth(assets.counterTops[0], width) * 1.2f};

    float firstCTopPosX {Constants::XUnit * 60};
    float secondCTopPosX {firstCTopPosX + width};
    float posY {Constants::YUnit * 54};
    float layer {0};

    for (int i {0} ; i < BigCounterTops::Count ; ++i){
        buttons[i].bounds = {firstCTopPosX, posY + layer * height, width, height};
        buttons[++i].bounds = {secondCTopPosX, posY + layer * height, width, height};
        ++layer;
    }
}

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

    processBigCounterTops(game);
    processCuttingBoard(game);
    processKnifeHolder(game);
}

void updateRightScreenButtons(GameplayButtons& buttons){
    for (int i {0} ; i < BigCounterTops::Count ; ++i){
        buttons.bigCounterTops[i].update();
    }
    
    buttons.cuttingBoard.update();
    buttons.knifeHolder.update();
}

void processBigCounterTops(Game& game){
    Button* buttons {game.buttons.gameplayButtons.bigCounterTops};
    Ingredient& hand {game.gameData.ingredientOnHand};
    HandTool tool {game.gameData.tool};

    static constexpr char bigCounterTopIngredients[] {
        Ingredients::SwissCheese, 
        Ingredients::CheddarCheese, 
        Ingredients::Onion, 
        Ingredients::Tomato
    }; 

    for (int i {0} ; i < BigCounterTops::Count ; ++i){
        if (tool == HandTool::Hand && buttons[i].isClicked()){
            if (hand.ingredient == Ingredients::None){
                hand = {bigCounterTopIngredients[i], IngredientState::NeedPreparation, 0, getRemaingCuts({bigCounterTopIngredients[i]})};
            }
            else if (hand.ingredient == bigCounterTopIngredients[i]){
                hand.ingredient = Ingredients::None;
            }
        }
    }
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

    drawBigCounterTops(game);
    drawCuttingBoard(game);
    drawKnifeHolder(game);
}

void drawBigCounterTops(const Game& game){
    const Texture2D* texs {game.assets.gameplayAssets.bigCounterTops};
    const Button* buttons {game.buttons.gameplayButtons.bigCounterTops};

    for (int i {0} ; i < BigCounterTops::Count ; ++i){
        Rectangle bounds {buttons[i].bounds};
        Rectangle dest {bounds.x, bounds.y, bounds.width, heightFromWidth(texs[i], bounds.width)};
        drawTexture(texs[i], dest);
    }
}

void drawCuttingBoard(const Game& game){

}

void drawKnifeHolder(const Game& game){
    Rectangle bounds {game.buttons.gameplayButtons.knifeHolder.bounds};
    DrawRectangle(bounds.x, bounds.y, bounds.width, bounds.height, BLUE);
}