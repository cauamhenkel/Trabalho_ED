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

void initializeDeliverBells(Button buttons[], GameplayAssets& assets){
    float posY {Constants::YUnit * 40};
    float center {Constants::ScreenWidth / 2.0f};
    float width {Constants::XUnit * 5};
    float height {heightFromWidth(assets.bell, width)};
    float bellDist {Constants::XUnit * 20};

    buttons[Clients::Center].bounds = {center - width / 2.0f, posY, width, height};
    
    buttons[Clients::Left].bounds = {center - width / 2.0f - bellDist - width, posY, width, height};
    
    buttons[Clients::Right].bounds = {center + width / 2.0f + bellDist, posY, width, height};
}

void initializePerishablePiles(Button buttons[], GameplayAssets& assets){
    float width {Constants::XUnit * 7};
    float height {Constants::YUnit * 25};
    float initPosX {Constants::XUnit * 70};
    float posY {Constants::YUnit * 46};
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

void initializeTrash(Button& button, GameplayAssets& assets){
    float posX {Constants::XUnit * 9};
    float posY {Constants::YUnit * 85};
    float width {Constants::XUnit * 10};
    float height {heightFromWidth(assets.trash, width)};

    button.bounds = {posX, posY, width, height};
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
    processDeliverBells(game);
    processPerishables(game);
    processPlates(game);
    processTrash(game);
}

void updateMainScreenButtons(GameplayButtons& buttons){
    updateButtons(buttons.deliverBells, Constants::ClientsBeingServed);
    updateButtons(buttons.breads, Breads::Count);
    updateButtons(buttons.bottles, Bottles::Count);
    updateButtons(buttons.counterTops, CounterTops::Count);
    updateButtons(buttons.perishables, Perishables::Count);
    updateButtons(buttons.plates, Plates::Count);

    buttons.trash.update();
}

void processBreads(Game& game){
    Button* buttons {game.buttons.gameplayButtons.breads};
    char breads[] {
        Ingredients::TopBread,
        Ingredients::BottomBread
    };
    Ingredient& hand {game.gameData.ingredientOnHand};
    HandTool tool {game.gameData.tool};

    for (int i {0} ; i < Breads::Count ; ++i){
        if (tool == HandTool::Hand && buttons[i].isClicked()){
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
    HandTool tool {game.gameData.tool};

    for (int i {0} ; i < Bottles::Count ; ++i){
        if (tool == HandTool::Hand && buttons[i].isClicked()){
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
    static constexpr char counterTopIngredients[] {
        Ingredients::Lettuce, 
        Ingredients::Pickles, 
        Ingredients::SwissCheese, 
        Ingredients::CheddarCheese, 
        Ingredients::Onion, 
        Ingredients::Tomato
    };  

    Ingredient& hand {game.gameData.ingredientOnHand};
    HandTool tool {game.gameData.tool};

    int* stock {game.gameData.counterTops};
    Button* buttons {game.buttons.gameplayButtons.counterTops};

    for (int i {0} ; i < CounterTops::Count ; ++i){
        if (tool == HandTool::Hand && buttons[i].isClicked()){
            if (hand.ingredient == Ingredients::None){                 // mão vazia: pega
                if (isUnlimited(i) || stock[i] > 0){
                    hand = {counterTopIngredients[i], IngredientState::Prepared, 0};
                    if (!isUnlimited(i)){
                        --stock[i];
                    } 
                }
            }
            else if (hand.ingredient == counterTopIngredients[i]){      // ingrediente certo na mão: devolve
                if (!isUnlimited(i)){
                    ++stock[i];
                } 
                hand.ingredient = Ingredients::None;
            }
        }
    }
}

void processDeliverBells(Game& game){
    Button* bells {game.buttons.gameplayButtons.deliverBells};
    Hamburger* burgers {game.gameData.burgers};
    Client* clients {game.gameData.currentClients};
    HandTool tool {game.gameData.tool};
    
    for (int i {0} ; i < Constants::ClientsBeingServed ; ++i){
        if (tool == HandTool::Hand && bells[i].isClicked()){

            if (!clients[i].valid || clients[i].timeOfDeliver > 0){
                continue;
            }

            deliverBurger(burgers[i], clients[i], game.gameData.points, game.gameData.checkers[i]);
            burgers[i].destroy();
        }
    }
}

void processPerishables(Game& game){
    Button* buttons {game.buttons.gameplayButtons.perishables};
    MinHeap* piles {game.gameData.perishablePiles};
    Ingredient& hand {game.gameData.ingredientOnHand};
    HandTool tool {game.gameData.tool};
    
    char ing[]{
        Ingredients::BurgerMeat,
        Ingredients::Bacon,
        Ingredients::FriedEgg
    };

    for (int i {0} ; i < Perishables::Count ; ++i){
        if (tool == HandTool::Hand && buttons[i].isClicked()){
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
    HandTool tool {game.gameData.tool};

    static constexpr char bottles[] {
        Ingredients::Ketchup,
        Ingredients::Mustard
    };

    for (int i {0} ; i < Plates::Count ; ++i){
        if(tool == HandTool::Hand && buttons[i].isClicked()){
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

void processTrash(Game& game){
    Button& trashButton {game.buttons.gameplayButtons.trash};
    Ingredient& hand {game.gameData.ingredientOnHand};
    if (trashButton.isClicked() && hand.state != IngredientState::Bottle){
        hand = {Ingredients::None, IngredientState::Prepared, 0};
    }
}

/* Funções gráficas */
void drawMainScreen(const Game& game){
    drawBackground(game);
    drawClients(game);
    drawCounter(game);

    drawBreads(game);
    drawBottles(game);
    drawBurgers(game);
    drawCounterTops(game);
    drawDeliverBells(game);
    drawPerishables(game);
    drawTrash(game);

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
    Texture2D tex {game.assets.gameplayAssets.background};
    Rectangle dest {0.0f, 0.0f, (float)Constants::ScreenWidth, heightFromWidth(tex, (float)Constants::ScreenWidth)};
    drawTexture(tex, dest);
}

void drawWallBackground(const Game& game){
    Texture2D tex {game.assets.gameplayAssets.wallBackground};
    Rectangle dest {0.0f, 0.0f, (float)Constants::ScreenWidth, heightFromWidth(tex, (float)Constants::ScreenWidth)};
    drawTexture(tex, dest);
}

void drawClients(const Game& game){
    const Client* currClients {game.gameData.currentClients};
    const GameplayAssets& assets {game.assets.gameplayAssets};
    Texture2D speechBubbleTex {game.assets.gameplayAssets.speechBubble};

    float center {Constants::ScreenWidth / 2.0f};
    float clientPosY {Constants::YUnit * 12};
    
    float clientWidth {Constants::XUnit * 10};
    float clientDist {Constants::XUnit * 25};

    float sbPosY {Constants::YUnit * 10};
    float sbWidth {Constants::XUnit * 10};
    float sbHeight {heightFromWidth(speechBubbleTex, sbWidth)};
    float sbDist {};

    float orderWidth {Constants::XUnit * 6};
    float orderPosY {sbPosY + sbHeight - Constants::YUnit * 2.5f};

    float clientCenterPosX {center - clientWidth / 2.0f};
    if (currClients[Clients::Center].valid){
        Texture2D clientCenterTex {getClientTex(currClients[Clients::Center], assets.clients[currClients[Clients::Center].id])};
        float clientCenterHeight {heightFromWidth(clientCenterTex, clientWidth)};
        Rectangle centerDest {clientCenterPosX, clientPosY, clientWidth, clientCenterHeight};
        drawTexture(clientCenterTex, centerDest);
        
        Rectangle sbCenterDest {clientCenterPosX - sbDist - sbWidth, sbPosY, sbWidth, sbHeight};
        drawTexture(speechBubbleTex, sbCenterDest);

        drawOrder(currClients[Clients::Center].order.order, assets.ingredients, assets.ingResizes, orderWidth, orderPosY , sbCenterDest.x + sbCenterDest.width / 2.5f);
    }

    if (currClients[Clients::Left].valid){
        Texture2D clientLeftTex {getClientTex(currClients[Clients::Left], assets.clients[currClients[Clients::Left].id])};
        float clientLeftHeight {heightFromWidth(clientLeftTex, clientWidth)};
        Rectangle leftDest {clientCenterPosX - clientDist, clientPosY, clientWidth, clientLeftHeight};
        drawTexture(clientLeftTex, leftDest);

        Rectangle sbLeftDest {leftDest.x - sbDist - sbWidth, sbPosY, sbWidth, sbHeight};
        drawTexture(speechBubbleTex, sbLeftDest);

        drawOrder(currClients[Clients::Left].order.order, assets.ingredients, assets.ingResizes, orderWidth, orderPosY , sbLeftDest.x + sbLeftDest.width / 2.5f);
    }
    
    if (currClients[Clients::Right].valid){
        Texture2D clientRightTex {getClientTex(currClients[Clients::Right], assets.clients[currClients[Clients::Right].id])};
        float clientRightHeight {heightFromWidth(clientRightTex, clientWidth)};
        Rectangle rightDest {clientCenterPosX + clientDist, clientPosY, clientWidth, clientRightHeight};
        drawTexture(clientRightTex, rightDest);

        Rectangle sbRightDest {rightDest.x - sbDist - sbWidth, sbPosY, sbWidth, sbHeight};
        drawTexture(speechBubbleTex, sbRightDest);

        drawOrder(currClients[Clients::Right].order.order, assets.ingredients, assets.ingResizes, orderWidth, orderPosY , sbRightDest.x + sbRightDest.width / 2.5f);
    }
}

void drawCounter(const Game& game){
    Texture2D tex {game.assets.gameplayAssets.counter};
    Rectangle dest {0.0f, Constants::YUnit * 40, (float)Constants::ScreenWidth, heightFromWidth(tex, (float)Constants::ScreenWidth)};
    drawTexture(tex, dest);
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
        drawTexture(tex, dest);
    }
}

void drawDeliverBells(const Game& game){
    const Button* buttons {game.buttons.gameplayButtons.deliverBells};
    Texture2D tex {game.assets.gameplayAssets.bell};
    
    for (int i {0} ; i < Constants::ClientsBeingServed ; i++){
        drawTexture(tex, buttons[i].bounds);
    }
}

void drawPerishables(const Game& game){
    const MinHeap* piles {game.gameData.perishablePiles};
    Texture2D plateTex {game.assets.gameplayAssets.plate};

    for (int i {0} ; i < Perishables::Count ; ++i){
        Rectangle bounds {game.buttons.gameplayButtons.perishables[i].bounds};
        float posX {bounds.x};
        float initPosY {bounds.y + bounds.height};
        float accHeight {Constants::YUnit};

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

void drawTrash(const Game& game){
    Rectangle bounds {game.buttons.gameplayButtons.trash.bounds};
    Texture2D tex {game.assets.gameplayAssets.trash};

    drawTexture(tex, bounds);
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

IngredientState getNewState(const Ingredient& ing){
    // Esse é o estado retornado após passar o turno final na chapa
    switch (ing.ingredient){
    case Ingredients::BurgerMeat:
        switch (ing.state){
        case IngredientState::NeedPreparation:
            return IngredientState::HalfPrepared;
        case IngredientState::HalfPrepared:
            return IngredientState::Burnt;
        case IngredientState::HalfPreparedFlipped:
            return IngredientState::Prepared;
        case IngredientState::Prepared:
            return IngredientState::Burnt;
        }

    case Ingredients::Bacon:
        switch (ing.state){
        case IngredientState::NeedPreparation:
            return IngredientState::Prepared;
        case IngredientState::Prepared:
            return IngredientState::Burnt;
        }

    case Ingredients::FriedEgg:
        switch (ing.state){
        case IngredientState::HalfPrepared:
            return IngredientState::Prepared;
        case IngredientState::Prepared:
            return IngredientState::Burnt;
        }

    default:
        return ing.state;
    }
}

int getRemainingTurns(const Ingredient& ing){
    // Basicamente:
    // Need preparation é usado para pegar os turnos que vai durar ao sair do inventario padrao
    // Todos os outros são usados na troca de turno e geração de um novo ingrediente pronto

    switch (ing.ingredient){
    case Ingredients::BurgerMeat:
        switch (ing.state){
        case IngredientState::NeedPreparation:
            return 2;
        case IngredientState::HalfPrepared:
            return 2;
        case IngredientState::HalfPreparedFlipped: // Nem sei se tem alguma situação que vai ser usado
            return 1;
        case IngredientState::Prepared:
            return 2;
        }
    
    case Ingredients::Bacon:
        switch (ing.state){
        case IngredientState::NeedPreparation:
            return 2;
        case IngredientState::Prepared:
            return 2;
        }

    case Ingredients::FriedEgg:
        switch (ing.state){
        case IngredientState::NeedPreparation:
            return 1;
        case IngredientState::Prepared:
            return 1;
        }
    
    default:
        return ing.remainingTurns;
    }
}

int getTurnsForPerishablePiles(const char ing){
    switch (ing){
    case Ingredients::BurgerMeat:
        return 4;
    case Ingredients::Bacon:
        return 4;
    case Ingredients::FriedEgg:
        return 3;
    default:
        return 1;
    }
}

int getRemaingCuts(const Ingredient& ing){
    switch (ing.ingredient){
        case Ingredients::SwissCheese:
            return 4;
        case Ingredients::CheddarCheese:
            return 4;
        case Ingredients::Tomato:
            return 3;
        case Ingredients::Onion:
            return 3;
        default:
            return 2;
    }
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
        float heightAdjustment {texHeight * resize.heightAdjustment};
        
        Rectangle dest {center, (initPosY - texHeight / 2.0f - heightAdjustment - accHeight), newWidth, texHeight};
        drawTexture(tex, dest, true);

        // pega a altura acumulada, 0 é o prato
        accHeight += texHeight * resize.step;
        // vai de tras pra frente
        curIng = curIng->prev;
    }
}

void drawOrder(const std::string_view order, const Texture2D textures[], const IngResize resizes[], float width, float initPosY, float center){
    // Começa com o pão de baixo que nunca tem nos pedidos
    Ingredient ing {Ingredients::BottomBread, IngredientState::Prepared, 0};
    Texture2D tex {getIngredientTex(textures, ing)};
    IngResize resize {resizes[getIngredientTexId(ing)]};
    
    float accHeight {Constants::YUnit * 3};
    float newWidth {width * resize.widthScale};
    float texHeight {heightFromWidth(tex, newWidth)};

    Rectangle dest {center, (initPosY - texHeight / 2.0f), newWidth, texHeight};
    drawTexture(tex, dest, true);

    // desenha ingrediente por ingrediente
    for (char c : order){
        // pega o ingrediente novo do pedido
        ing.ingredient = c;
        tex = getIngredientTex(textures, ing);
        resize = resizes[getIngredientTexId(ing)];

        newWidth = width * resize.widthScale;
        texHeight = heightFromWidth(tex, newWidth);

        dest = {center, (initPosY - texHeight / 2.0f) - accHeight, newWidth, texHeight};
        drawTexture(tex, dest, true);

        // distancia entre os ingredientes
        accHeight += Constants::YUnit * 3;
    }
}