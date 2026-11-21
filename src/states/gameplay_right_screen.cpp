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
 
void initializeCuttingBoard(Button button[], GameplayAssets& assets){
    float posY {Constants::YUnit * 60};
    float initPosX {Constants::XUnit * 15};
    float width {Constants::XUnit * 9};
    float height {width};
    float dist {Constants::XUnit * 4};
 
    button[CuttingBoard::Board].bounds = {initPosX, posY, width, height};
    button[CuttingBoard::Pile]. bounds = {initPosX + width + dist, posY, width, height};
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
    
    for (int i {0} ; i < CuttingBoard::Count ; ++i){
        buttons.cuttingBoard[i].update();
    }
 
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
            else if (hand.ingredient == bigCounterTopIngredients[i] && hand.state == IngredientState::NeedPreparation){
                hand.ingredient = Ingredients::None;
            }
        }
    }
}
 
void processCuttingBoard(Game& game){
    Button* buttons {game.buttons.gameplayButtons.cuttingBoard};
    
    Ingredient& boardSlot {game.gameData.cuttingBoard};
    Hamburger& pile {game.gameData.cutPile};
    int* counterTops {game.gameData.counterTops};
 
    Ingredient& hand {game.gameData.ingredientOnHand};
    HandTool tool {game.gameData.tool};
 
    static constexpr char validIngredients[] {
        Ingredients::SwissCheese, 
        Ingredients::CheddarCheese, 
        Ingredients::Onion, 
        Ingredients::Tomato
    }; 
 
    bool validIngredient {false};
    for (int i {0} ; i < std::size(validIngredients) ; ++i){
        if (boardSlot.ingredient == validIngredients[i]){
            validIngredient = true;
        }
    }
 
    if (buttons[CuttingBoard::Board].isClicked()){
        if (tool == HandTool::Hand && hand.ingredient != Ingredients::None && boardSlot.ingredient == Ingredients::None){
            boardSlot = hand;
            hand.ingredient = Ingredients::None;
        }
        else if (tool == HandTool::Hand && hand.ingredient == Ingredients::None){
            hand = boardSlot;
            boardSlot.ingredient = Ingredients::None;
        }
        if (tool == HandTool::Knife && validIngredient){
            pile.addIngredient({boardSlot.ingredient, IngredientState::Prepared});
            --boardSlot.remainingCuts;
            game.gameData.stamina -= Constants::CutIngredient;
            if (boardSlot.remainingCuts <= 0){
                boardSlot.ingredient = Ingredients::None;
            }
        }
    }
    if (buttons[CuttingBoard::Pile].isClicked()){
        if (tool == HandTool::Hand && hand.ingredient == Ingredients::None){
            pile.removeIngredient(hand);
        }
        else if (tool == HandTool::Hand && hand.ingredient !=Ingredients::None && hand.state == IngredientState::Prepared){
            bool validIngredient {false};
            for (int i {0} ; i < std::size(validIngredients) ; ++i){
                if (hand.ingredient == validIngredients[i]){
                    validIngredient = true;
                }
            }
            if (validIngredient){
                pile.addIngredient(hand);
                hand.ingredient = Ingredients::None;
            }
            
        }
        if (tool == HandTool::Knife){
            Ingredient out {};
            game.gameData.stamina -= Constants::SendPile;
            while (pile.size > 0){
                pile.removeIngredient(out);
                switch (out.ingredient){
                case Ingredients::SwissCheese:
                    ++counterTops[CounterTops::SwissCheese];
                    break;
                case Ingredients::CheddarCheese:
                    ++counterTops[CounterTops::CheddarCheese];
                    break;
                case Ingredients::Tomato:
                    ++counterTops[CounterTops::Tomato];
                    break;
                case Ingredients::Onion:
                    ++counterTops[CounterTops::Onion];
                    break;
                }
            }
        }
    }
}
 
void processKnifeHolder(Game& game){
    Button& button {game.buttons.gameplayButtons.knifeHolder};
    HandTool& tool {game.gameData.tool};
 
    if (tool == HandTool::Hand && button.isClicked()){
        tool = HandTool::Knife;
        game.gameData.knifeHolderOnPlace = false;
        game.gameData.stamina -= Constants::PickTool;
    }
    else if (tool == HandTool::Knife && button.isClicked()){
        tool = HandTool::Hand;
        game.gameData.knifeHolderOnPlace = true;
    }
}
 
/* Funções gráficas */
void drawRightScreen(const Game& game){
    drawWallBackground(game);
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
    const GameplayAssets& assets {game.assets.gameplayAssets};
    const Button* buttons {game.buttons.gameplayButtons.cuttingBoard};
 
    const Ingredient& boardSlot {game.gameData.cuttingBoard};
    const Hamburger& pile {game.gameData.cutPile};
 
    Rectangle boardBounds {buttons[CuttingBoard::Board].bounds};
    Rectangle pileBounds {buttons[CuttingBoard::Pile].bounds};
 
    float xMargin {Constants::XUnit * 2};
    float yMargin {Constants::YUnit};
    float posX {boardBounds.x - xMargin};
    float width {pileBounds.x + pileBounds.width - boardBounds.x + 2 * xMargin};
    float height {heightFromWidth(assets.board, width)};
    float posY {(boardBounds.y + boardBounds.height / 2.0f) - height / 2.0f};
 
    // desenha a tábua em si
    drawTexture(assets.board, {posX, posY, width, height});
 
    // desenha os ingredientes sobre a tábua
    if (boardSlot.ingredient != Ingredients::None){
        Vector2 posIngBoard {boardBounds.x + boardBounds.width / 2.0f, boardBounds.y + boardBounds.height / 2.0f};
        drawIngredient(assets.ingredients, boardSlot, posIngBoard, boardBounds.width * 0.6f);
    }
 
    // desenhando a pilha (sim é um "hamburguer")
    if (pile.size > 0){
        float width {pileBounds.width};
        float initPosY {pileBounds.y + pileBounds.height - yMargin};
        float center {pileBounds.x + pileBounds.width / 2.0f};
        drawBurger(pile, assets.ingredients, assets.ingResizes, width, initPosY, center);
    }
}
 
void drawKnifeHolder(const Game& game){
    Rectangle bounds {game.buttons.gameplayButtons.knifeHolder.bounds};
    float centerX {bounds.x + bounds.width / 2.0f};
    float centerY {bounds.y + bounds.height / 2.0f};
    if (game.gameData.knifeHolderOnPlace){
        const GameplayAssets& assets {game.assets.gameplayAssets};
        float height {bounds.height * 0.8f};
        float width {widthFromHeight(assets.knifeHolder, height)};
        drawTexture(assets.knifeHolder, {centerX, centerY, width, height}, true);
    }
    // desenha o suporte para saber onde colocar depois
    float holderWidth {bounds.width * 0.3f};
    float holderHeight {bounds.height * 0.05f};
    DrawRectangle(centerX - holderWidth / 2.0f, centerY - holderHeight / 2.0f - Constants::YUnit * 2.0f, holderWidth, holderHeight, BLACK);
}