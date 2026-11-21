#include "gameplay_left_screen.hpp"

/* Funções lógicas */
void initializeFridge(Button buttons[], GameplayAssets& assets){
    float posY {Constants::YUnit * 60};
    float initPosX {Constants::XUnit * 6};
    float width {Constants::XUnit * 12};
    float height {Constants::YUnit * 16};

    for (int i {0} ; i < Perishables::Count ; ++i){
        buttons[i].bounds = {initPosX + i * width, posY, width, height};
    }
}

void initializeGriddle(Button buttons[], GameplayAssets& assets){
    float initPosX {Constants::XUnit * 55};
    float initPosY {Constants::YUnit * 57};
    float slotWidth {Constants::XUnit * 6};
    float slotHeight {slotWidth};
    float xDist {Constants::XUnit * 3};

    int rows {2};
    int collumns {3};

    for (int i {0} ; i < rows ; ++i){
        for (int j {0} ; j < collumns ; ++j){
            buttons[i * collumns + j].bounds = {initPosX + (slotWidth + xDist) * j, initPosY + slotHeight * i, slotWidth, slotHeight};
        }
    }
}

void initializeSpatulaHolder(Button& button, GameplayAssets& assets){
    float posX {Constants::XUnit * 63};
    float posY {Constants::YUnit * 6};
    float width {Constants::XUnit * 8};
    float height {Constants::YUnit * 18};

    button.bounds = {posX, posY, width, height};
}

void processLeftScreen(Game& game){
    updateLeftScreenButtons(game.buttons.gameplayButtons);
    // testa para mudar de tela
    Vector2 mousePos {GetMousePosition()};
    if (mousePos.x > Constants::XUnit * 95 && mousePos.y < Constants::ScreenHeight /2.0f && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        game.gameData.currentScreen = GameplayState::MainScreen;
        return; // o clique já foi usado para trocar de tela, não pode também clicar em um botão
    }

    processFridge(game);
    processGriddle(game);
    processSpatulaHolder(game);
}
void updateLeftScreenButtons(GameplayButtons& buttons){
    updateButtons(buttons.griddle, Constants::GriddleSlots);
    updateButtons(buttons.fridge, Perishables::Count);
    
    buttons.spatulaHolder.update();
}

void processFridge(Game& game){
    Button* buttons {game.buttons.gameplayButtons.fridge};
    Ingredient& hand {game.gameData.ingredientOnHand};
    HandTool tool {game.gameData.tool};

    static constexpr char fridgeIngredients[] {
        Ingredients::BurgerMeat,
        Ingredients::Bacon,
        Ingredients::FriedEgg
    };

    for (int i {0} ; i < Perishables::Count ; ++i){
        if (tool == HandTool::Hand && buttons[i].isClicked()){
            if (hand.ingredient == Ingredients::None){
                int remainingTurns {getRemainingTurns({fridgeIngredients[i], IngredientState::NeedPreparation, 0})};
                hand = {fridgeIngredients[i], IngredientState::NeedPreparation, remainingTurns};
            }
            else if (hand.ingredient == fridgeIngredients[i] && hand.state == IngredientState::NeedPreparation){
                hand = {Ingredients::None, IngredientState::Prepared, 0};
            }
        }
    }
}

void processGriddle(Game& game){
    Button* buttons {game.buttons.gameplayButtons.griddle};
    Ingredient* slots {game.gameData.griddle};
    Ingredient& hand {game.gameData.ingredientOnHand};
    HandTool tool {game.gameData.tool};
    Ingredient none {Ingredients::None, IngredientState::Prepared, 0};
    MinHeap* piles {game.gameData.perishablePiles};

    static constexpr char validIngredients[]{
        Ingredients::BurgerMeat,
        Ingredients::Bacon,
        Ingredients::FriedEgg
    };

    for (int i {0} ; i < Constants::GriddleSlots ; ++i){
        if (tool == HandTool::Hand && buttons[i].isClicked()){
            if (slots[i].ingredient == Ingredients::None){
                // muda o estado do ovo para sair da casca
                if (hand.ingredient == Ingredients::FriedEgg && hand.state == IngredientState::NeedPreparation){
                    hand.state = IngredientState::HalfPrepared;
                }
                for (int j {0} ; j < std::size(validIngredients) ; ++j){
                    if (hand.ingredient == validIngredients[j]){
                        slots[i] = hand;
                        hand = none;
                    }
                }
            }
        }
        if (tool == HandTool::Spatula && buttons[i].isClicked() && slots[i].ingredient != Ingredients::None){
            game.gameData.stamina -= Constants::sendIngredient;
            if (slots[i].ingredient == Ingredients::BurgerMeat){
                if (slots[i].state == IngredientState::Prepared){
                    slots[i].remainingTurns = getTurnsForPerishablePiles(Ingredients::BurgerMeat);
                }
                piles[Perishables::Meat].insert(slots[i]);
            }
            if (slots[i].ingredient == Ingredients::Bacon){
                if (slots[i].state == IngredientState::Prepared){
                    slots[i].remainingTurns = getTurnsForPerishablePiles(Ingredients::Bacon);
                }
                piles[Perishables::Bacon].insert(slots[i]);
            }
            if (slots[i].ingredient == Ingredients::FriedEgg){
                if (slots[i].state == IngredientState::Prepared){
                    slots[i].remainingTurns = getTurnsForPerishablePiles(Ingredients::FriedEgg);
                }
                piles[Perishables::FriedEgg].insert(slots[i]);
            }
            slots[i] = none;
        }
        // testa o botão direito (serve só pra virar o hamburguer)
        if (tool == HandTool::Spatula && buttons[i].isClicked(true)){
            if (slots[i].ingredient == Ingredients::BurgerMeat && slots[i].state == IngredientState::HalfPrepared){
                slots[i].state = IngredientState::HalfPreparedFlipped;
                slots[i].remainingTurns = getRemainingTurns(slots[i]);
                game.gameData.stamina -= Constants::FlipBurger;
            }
        }
    }
}

void processSpatulaHolder(Game& game){
    Button& button {game.buttons.gameplayButtons.spatulaHolder};
    HandTool& tool {game.gameData.tool};

    if (tool == HandTool::Hand && button.isClicked()){
        tool = HandTool::Spatula;
        game.gameData.spatulaHolderOnPlace = false;
        game.gameData.stamina -= Constants::PickTool;
    }
    else if (tool == HandTool::Spatula && button.isClicked()){
        tool = HandTool::Hand;
        game.gameData.spatulaHolderOnPlace = true;
    }
}

/* Funções gráficas */
void drawLeftScreen(const Game& game){
    drawWallBackground(game);
    drawCounter(game);
    // desenha a seta para mudar de tela
    Vector2 mousePos {GetMousePosition()};
    if (mousePos.x > Constants::XUnit * 95 && mousePos.y < Constants::ScreenHeight /2.0f){
        drawArrow(game.assets.gameplayAssets.arrow, true);
    }

    drawFridge(game);
    drawGriddle(game);
    drawSpatulaHolder(game);
}

void drawFridge(const Game& game){
    const Button* buttons {game.buttons.gameplayButtons.fridge};
    const ButtonTextures* texs {game.assets.gameplayAssets.fridges};

    for (int i{0} ; i < Perishables::Count ; ++i){
        Rectangle bounds {buttons[i].bounds};
        Texture2D tex {getButtonTex(buttons[i], texs[i])};
        float width {bounds.width};
        float height {heightFromWidth(tex, width)};

        Rectangle src {0.0f, 0.0f, (float)tex.width, (float)tex.height};
        Rectangle dest {bounds.x, bounds.y + bounds.height, width, height};
        Vector2 origin {0.0f, dest.height};
        DrawTexturePro(tex, src, dest, origin, 0.0f, WHITE);
    }
}

void drawGriddle(const Game& game){
    const Button* buttons {game.buttons.gameplayButtons.griddle};
    const Ingredient* slots {game.gameData.griddle};
    const GameplayAssets& assets {game.assets.gameplayAssets};

    float xMargin {Constants::XUnit};
    float yMargin {Constants::XUnit};

    Rectangle boundsLeftCorner {buttons[0].bounds};
    Rectangle boundsRightCorner {buttons[Constants::GriddleSlots - 1].bounds};

    float posX {boundsLeftCorner.x - xMargin};
    float posY {boundsLeftCorner.y - yMargin};
    float griddleWidth {(boundsRightCorner.x + boundsRightCorner.width) - boundsLeftCorner.x + 2 * xMargin};
    float griddleHeight {heightFromWidth(assets.griddle, griddleWidth)};

    drawTexture(assets.griddle, {posX, posY, griddleWidth, griddleHeight});

    for (int i {0} ; i < Constants::GriddleSlots ; ++i){
        Rectangle bounds {buttons[i].bounds};
        Vector2 center {bounds.x + bounds.width / 2.0f, bounds.y + bounds.height / 2.0f};
        float highlightWidth {bounds.width * 0.8f};
        float highlightHeight {heightFromWidth(assets.hightlight, highlightWidth)};
        // pequeno fator de correção no y pra ficar um pouco mais bonito
        drawTexture(assets.hightlight, {center.x, center.y + Constants::YUnit * 0.5f, highlightWidth, highlightHeight}, true);
    
        if (slots[i].ingredient != Ingredients::None){
            drawIngredient(game.assets.gameplayAssets.ingredients, slots[i], center, bounds.width * 0.75f);
        }
    }
}

void drawSpatulaHolder(const Game& game){
    Rectangle bounds {game.buttons.gameplayButtons.spatulaHolder.bounds};
    float centerX {bounds.x + bounds.width / 2.0f};
    float centerY {bounds.y + bounds.height / 2.0f};
    if (game.gameData.spatulaHolderOnPlace){
        const GameplayAssets& assets {game.assets.gameplayAssets};
        float height {bounds.height * 0.8f};
        float width {widthFromHeight(assets.spatulaHolder, height)};
        drawTexture(assets.spatulaHolder, {centerX, centerY, width, height}, true);
    }
    // desenha o suporte para saber onde colocar depois
    float holderWidth {bounds.width * 0.3f};
    float holderHeight {bounds.height * 0.05f};
    DrawRectangle(centerX - holderWidth / 2.0f, centerY - holderHeight / 2.0f, holderWidth, holderHeight, BLACK);
}