#include "gameplay_main_screen.hpp"

/* Funções lógicas */
void initializeBreads(Button buttons[], GameplayAssets& assets){
    Texture2D* texs {assets.breads};
    
    float center {Constants::ScreenWidth / 2.0f};
    float windowsDist {Constants::XUnit * 2};
    float posY {Constants::YUnit * 85};
    float height {Constants::YUnit * 12};
    float width {widthFromHeight(texs[Breads::TopBread], height)};

    buttons[Breads::TopBread].bounds = {center - width - windowsDist, posY, width, height};
    buttons[Breads::BottomBread].bounds = {center + windowsDist, posY, width, height};
}

void initializeBottles(Button buttons[], GameplayAssets& assets){
    Texture2D bottles[] {
        assets.ingredients[IngredientsTex::KetchupBottle],
        assets.ingredients[IngredientsTex::MustardBottle]
    };

    float initPosY {Constants::YUnit * 52};
    float posX {Constants::XUnit * 2};
    float width {Constants::XUnit * 3};
    float height {heightFromWidth(bottles[0], width)};
    float accHeight {0};

    for (int i {0} ; i < Bottles::Count ; ++i){
        buttons[i].bounds = {posX, initPosY + accHeight, width, height};

        accHeight += height + Constants::YUnit;
    }
}

void initializeCounterTops(Button buttons[], GameplayAssets& assets){
    float width {Constants::XUnit * 8};
    // a altura é reduzida por causa da parte de baixo que tem perspectiva
    float height {heightFromWidth(assets.counterTops[0], width) * 0.75f};

    float firstCTopPosX {Constants::XUnit * 6};
    float secondCTopPosX {firstCTopPosX + width};
    float posY {Constants::YUnit * 55};
    float layer {0};

    for (int i {0} ; i < CounterTops::Count ; ++i){
        buttons[i].bounds = {firstCTopPosX, posY + layer * height, width, height};
        buttons[++i].bounds = {secondCTopPosX, posY + layer * height, width, height};
        ++layer;
    }
}

void initializePerishablePiles(Button buttons[], GameplayAssets& assets){
    float width {Constants::XUnit * 7};
    float height {Constants::YUnit * 25};
    float initPosX {Constants::XUnit * 70};
    float posY {Constants::YUnit * 40};
    float pilesDist {Constants::XUnit * 3};

    for (int i {0} ; i < Perishables::Count ; ++i){
        buttons[i].bounds = {initPosX + i * (width + pilesDist), posY, width, height};
    }
}

void initializePlates(Button buttons[], GameplayAssets& assets){
    // hitbox em que da pra clicar para botar o ingrediente no hamburguer
    float platesWidth {Constants::XUnit * 8};
    float platesHeight {Constants::YUnit * 25};
    float platesPosY {Constants::YUnit * 50};
    float platesDist {Constants::XUnit * 12};

    float centerPosX {Constants::ScreenWidth / 2.0f - platesWidth / 2.0f};
    buttons[Plates::Center].bounds = {centerPosX, platesPosY, platesWidth, platesHeight};

    float leftPosX {centerPosX - platesDist};
    buttons[Plates::Left].bounds = {leftPosX, platesPosY, platesWidth, platesHeight};

    float rightPosX {centerPosX + platesDist};
    buttons[Plates::Right].bounds = {rightPosX, platesPosY, platesWidth, platesHeight};
    
}

void processMainScreen(Game& game){
    updateMainScreenButtons(game.buttons.gameplayButtons);
    // testa para mudar de tela
    Vector2 mousePos {GetMousePosition()};
    if (mousePos.x < Constants::XUnit * 5 && mousePos.y < Constants::ScreenHeight /2.0f && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        game.gameData.currentScreen = GameplayState::LeftScreen;
        return; // o clique já foi usado para trocar de tela, não pode também clicar em um botão
    }
    if (mousePos.x > Constants::XUnit * 95 && mousePos.y < Constants::ScreenHeight /2.0f && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        game.gameData.currentScreen = GameplayState::RightScreen;
        return; // o clique já foi usado para trocar de tela, não pode também clicar em um botão
    }
    
    processBreads(game);
    processBottles(game);
    processCounterTops(game);
    processPerishables(game);
    processPlates(game);
}

void updateMainScreenButtons(GameplayButtons& buttons){
    updateButtons(buttons.breads, Breads::Count);
    updateButtons(buttons.bottles, Bottles::Count);
    updateButtons(buttons.counterTops, CounterTops::Count);
    updateButtons(buttons.perishables, Perishables::Count);
    updateButtons(buttons.plates, Plates::Count);
}

void processBreads(Game& game){
    Button* buttons {game.buttons.gameplayButtons.breads};
    char breads[] {
        Ingredients::TopBread,
        Ingredients::BottomBread
    };
    Ingredient& hand {game.gameData.ingredientOnHand};

    for (int i {0} ; i < Breads::Count ; ++i){
        if (buttons[i].isClicked()){
            if (hand.ingredient == Ingredients::None){
                hand = {breads[i], IngredientState::Prepared, 0};
            }
            else if (hand.ingredient == breads[i]){
                hand.ingredient = Ingredients::None;
            }
        }
    }
}

void processBottles(Game& game){
    Button* buttons {game.buttons.gameplayButtons.bottles};
    Ingredient bottles[] {
        {Ingredients::Ketchup, IngredientState::Bottle, 0},
        {Ingredients::Mustard, IngredientState::Bottle, 0}
    };
    Ingredient& hand {game.gameData.ingredientOnHand};

    for (int i {0} ; i < Bottles::Count ; ++i){
        if (buttons[i].isClicked()){
            if (hand.ingredient == Ingredients::None){
                hand = bottles[i];
                game.gameData.bottleOnPlace[i] = false;
            }
            else if (hand.ingredient == bottles[i].ingredient){
                hand.ingredient = Ingredients::None;
                game.gameData.bottleOnPlace[i] = true;
            }
        }
    }
}

void processCounterTops(Game& game){
    static constexpr char counterTopIngredient[] {
        Ingredients::Lettuce, 
        Ingredients::Pickles, 
        Ingredients::SwissCheese, 
        Ingredients::CheddarCheese, 
        Ingredients::Onion, 
        Ingredients::Tomato
    };  

    Ingredient& hand {game.gameData.ingredientOnHand};
    int* stock {game.gameData.counterTops};
    Button* buttons {game.buttons.gameplayButtons.counterTops};

    for (int i {0} ; i < CounterTops::Count ; ++i){
        if (buttons[i].isClicked()){
            if (hand.ingredient == Ingredients::None){                 // mão vazia: pega
                if (isUnlimited(i) || stock[i] > 0){
                    hand = {counterTopIngredient[i], IngredientState::Prepared, 0};
                    if (!isUnlimited(i)){
                        --stock[i];
                    } 
                }
            }
            else if (hand.ingredient == counterTopIngredient[i]){      // ingrediente certo na mão: devolve
                if (!isUnlimited(i)){
                    ++stock[i];
                } 
                hand.ingredient = Ingredients::None;
            }
        }
    }
}

void processPerishables(Game& game){
    Button* buttons {game.buttons.gameplayButtons.perishables};
    MinHeap* piles {game.gameData.perishablePiles};
    Ingredient& hand {game.gameData.ingredientOnHand};
    char ing[]{
        Ingredients::BurgerMeat,
        Ingredients::FriedEgg,
        Ingredients::Bacon
    };

    for (int i {0} ; i < Perishables::Count ; ++i){
        if (buttons[i].isClicked()){
            if (piles[i].size > 0 && hand.ingredient == Ingredients::None){
                piles[i].extractMin(hand);
            }
            else if (piles[i].size < piles[i].capacity && hand.ingredient == ing[i]){
                piles[i].insert(hand);
                hand.ingredient = Ingredients::None;
            }
        }
    }
}

void processPlates(Game& game){
    Button* buttons {game.buttons.gameplayButtons.plates};
    Ingredient& hand {game.gameData.ingredientOnHand};
    Hamburger* burgers {game.gameData.burgers};
    
    static constexpr char bottles[] {
        Ingredients::Ketchup,
        Ingredients::Mustard
    };

    for (int i {0} ; i < Plates::Count ; ++i){
        if(buttons[i].isClicked()){
            if (hand.ingredient == Ingredients::None){
                Ingredient out;
                // se tiver algo devolve, a não ser que seja molho
                if (burgers[i].removeIngredient(out)){
                    bool isBottle {false};
                    for (int j {0} ; j < Bottles::Count ; ++j){
                        if (out.ingredient == bottles[j]){
                            isBottle = true;
                        }
                    }
                    if (!isBottle){
                        hand = out;
                    }
                }
            }
            else if (burgers[i].size < Constants::BurgerMaxSize){
                bool isBottle {false};
                for (int j {0} ; j < Bottles::Count ; ++j){
                    if (hand.ingredient == bottles[j]){
                        isBottle = true;
                    }
                }

                if (!isBottle){
                    burgers[i].addIngredient(hand);
                    hand.ingredient = Ingredients::None;
                }
                else{
                    Ingredient sauce {hand.ingredient, IngredientState::Prepared, 0};
                    burgers[i].addIngredient(sauce);
                }
            }
        }
    }
}

/* Funções gráficas */
void drawMainScreen(const Game& game){
    drawBackground(game);

    drawBreads(game);
    drawBottles(game);
    drawBurgers(game);
    drawCounterTops(game);
    drawPerishables(game);

    // desenha as setas para mudar de tela
    Vector2 mousePos {GetMousePosition()};
    if (mousePos.x < Constants::XUnit * 5 && mousePos.y < Constants::ScreenHeight /2.0f){
        drawArrow(game.assets.gameplayAssets.arrow, false);
    }
    if (mousePos.x > Constants::XUnit * 95 && mousePos.y < Constants::ScreenHeight /2.0f){
        drawArrow(game.assets.gameplayAssets.arrow, true);
    }
}

void drawBackground(const Game& game){
    // desenha o fundo
    const GameplayAssets& assets {game.assets.gameplayAssets};
    Rectangle destBackground {0.0f, 0.0f, (float)Constants::ScreenWidth, (float)Constants::ScreenHeight};
    drawTexture(assets.background, destBackground, false);
}

void drawBreads(const Game& game){
    const Texture2D* texs {game.assets.gameplayAssets.breads};
    const Button* buttons {game.buttons.gameplayButtons.breads};

    for (int i {0} ; i < Breads::Count ; ++i){
        Rectangle dest {buttons[i].bounds};
        drawTexture(texs[i], dest, false);
    }
}

void drawBottles(const Game& game){
    const Texture2D bottleTexs[] {
        game.assets.gameplayAssets.ingredients[IngredientsTex::KetchupBottle],
        game.assets.gameplayAssets.ingredients[IngredientsTex::MustardBottle]
    };
    const Button* buttons {game.buttons.gameplayButtons.bottles};

    for (int i {0} ; i < Bottles::Count ; ++i){
        if (game.gameData.bottleOnPlace[i]){
            drawTexture(bottleTexs[i], buttons[i].bounds, false);
        }
    }
}

void drawBurgers(const Game& game){
    const Texture2D plateTex {game.assets.gameplayAssets.plate};
    const Texture2D* ingTexs {game.assets.gameplayAssets.ingredients};
    const Hamburger* burgers {game.gameData.burgers};
    
    for (int i {0} ; i < Plates::Count ; ++i){
        Rectangle bounds {game.buttons.gameplayButtons.plates[i].bounds};
        float initPosY {bounds.y + bounds.height};
        float width {bounds.width};
        float center {bounds.x + width / 2.0f};
        
        // desenha o prato
        float plateHeight {heightFromWidth(plateTex, width)};
        Rectangle plateDest {bounds.x, initPosY - plateHeight, width, plateHeight};
        drawTexture(plateTex, plateDest, false);

        // desenha o hamburger
        drawBurger(burgers[i], ingTexs, game.assets.gameplayAssets.ingResizes, width, initPosY, center);
    }
}

void drawCounterTops(const Game& game){
    Texture2D tex {};
    for (int i {0} ; i < CounterTops::Count ; ++i){
        tex = getCounterTopTex(game.assets.gameplayAssets.counterTops, game.gameData.counterTops[i], i);
        Rectangle bounds {game.buttons.gameplayButtons.counterTops[i].bounds};
        Rectangle dest {bounds.x, bounds.y, bounds.width, heightFromWidth(tex, bounds.width)};
        drawTexture(tex, dest, false);
    }
}

void drawPerishables(const Game& game){
    const MinHeap* piles {game.gameData.perishablePiles};
    Texture2D plateTex {game.assets.gameplayAssets.plate};

    for (int i {0} ; i < Perishables::Count ; ++i){
        Rectangle bounds {game.buttons.gameplayButtons.perishables[i].bounds};
        float posX {bounds.x};
        float initPosY {bounds.y + bounds.height};
        float accHeight {Constants::YUnit * 1.5f};

        // desenha um prato
        float plateHeight {heightFromWidth(plateTex, bounds.width)};
        drawTexture(plateTex, {posX, initPosY - plateHeight, bounds.width, heightFromWidth(plateTex, bounds.width)}, false);

        for (int j {piles[i].size - 1} ; j >= 0 ; --j){
            Ingredient ing {piles[i].arr[j]};
            IngredientsTex::Tex id {getIngredientTexId(ing)};

            Texture2D tex {getIngredientTex(game.assets.gameplayAssets.ingredients, ing)};
            IngResize resize {game.assets.gameplayAssets.ingResizes[id]};

            float width {bounds.width * resize.widthScale};
            float height {heightFromWidth(tex, width)};
            float center {bounds.x + bounds.width / 2.0f};

            Rectangle dest {center, (initPosY - accHeight - height / 2.0f), width, height};
            drawTexture(tex, dest, true);
            
            accHeight += height * resize.step;
        }
    }
}

/* Funções auxiliares lógicas */
bool isUnlimited(int counterTop){
    CounterTops::Id unlimiteds [] {
        CounterTops::Lettuce,
        CounterTops::Pickles
    };
    for (int i {0} ; i < std::size(unlimiteds) ; ++i){
        if (counterTop == unlimiteds[i]){
            return true;
        }
    }
    return false;
}

/* Funções auxiliares gráficas */
void drawBurger(const Hamburger& burger, const Texture2D textures[], const IngResize resizes[], float width, float initPosY, float center){
    const NodeDList* curIng {burger.bottom};
    // começa com um extra por conta do prato
    float accHeight {Constants::YUnit};
    for (int i {0} ; i < burger.size ; ++i){
        const Ingredient& ing {curIng->data};
        Texture2D tex {getIngredientTex(textures, ing)};
        IngResize resize {resizes[getIngredientTexId(ing)]};

        float newWidth {width * resize.widthScale};
        float texHeight {heightFromWidth(tex, newWidth)};
        
        Rectangle dest {center, (initPosY - texHeight / 2.0f) - accHeight, newWidth, texHeight};
        drawTexture(tex, dest, true);

        // pega a altura acumulada, 0 é o prato
        accHeight += texHeight * resize.step;
        // vai de tras pra frente
        curIng = curIng->prev;
    }
}
