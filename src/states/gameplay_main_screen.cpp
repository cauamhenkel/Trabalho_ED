#include "gameplay_main_screen.hpp"

/* Funções lógicas */
void processMainScreen(Game& game){
    updateMainScreenButtons(game.buttons.gameplayButtons);
    // testa para mudar de tela
    if (GetMousePosition().x < Constants::xUnit * 5 && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        game.gameData.currentScreen = GameplayState::LeftScreen;
    }
    if (GetMousePosition().x > Constants::xUnit * 95 && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        game.gameData.currentScreen = GameplayState::RightScreen;
    }
    
    processCounterTops(game);
}

void updateMainScreenButtons(GameplayButtons& buttons){
    updateButtons(buttons.counterTops, CounterTops::Count);
    updateButtons(buttons.plates, Plates::Count);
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
        if (!buttons[i].isClicked()){
            continue;
        } 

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
        break;                                                     // um clique, uma ação
    }
}

/* Funções gráficas */
void initializePlates(Button buttons[], GameplayAssets& assets){
    // hitbox em que da pra clicar para botar o ingrediente no hamburguer
    float platesWidth {Constants::xUnit * 8};
    float platesHeight {Constants::yUnit * 30};
    float platesPosY {Constants::yUnit * 35};
    float platesDist {Constants::xUnit * 12};

    float centerPosX {Constants::ScreenWidth / 2.0f - platesWidth / 2.0f};
    buttons[Plates::Center].bounds = {centerPosX, platesPosY, platesWidth, platesHeight};

    float leftPosX {centerPosX - platesDist};
    buttons[Plates::Left].bounds = {leftPosX, platesPosY, platesWidth, platesHeight};

    float rightPosX {centerPosX + platesDist};
    buttons[Plates::Right].bounds = {rightPosX, platesPosY, platesWidth, platesHeight};
    
}

void initializeCounterTops(Button buttons[], GameplayAssets& assets){
    float width {Constants::xUnit * 8};
    // a altura é reduzida por causa da parte de baixo que tem perspectiva
    float height {heightFromWidth(assets.counterTops[0], width) * 0.75f};

    float firstCTopPosX {Constants::xUnit * 12};
    float secondCTopPosX {firstCTopPosX + width};
    float posY {Constants::yUnit * 50};
    float layer {0};

    for (int i {0} ; i < CounterTops::Count ; ++i){
        buttons[i].bounds = {firstCTopPosX, posY + layer * height, width, height};
        buttons[++i].bounds = {secondCTopPosX, posY + layer * height, width, height};
        ++layer;
    }
}

void drawMainScreen(const Game& game){
    drawBackground(game);
    drawPlates(game);
    drawCounterTops(game);

    // desenha as setas para mudar de tela
    if (GetMousePosition().x < Constants::xUnit * 5){
        drawArrow(game.assets.gameplayAssets.arrow, false);
    }
    if (GetMousePosition().x > Constants::xUnit * 95){
        drawArrow(game.assets.gameplayAssets.arrow, true);
    }
}

void drawBackground(const Game& game){
    // desenha o fundo
    const GameplayAssets& assets {game.assets.gameplayAssets};
    float backgroundHeight {heightFromWidth(assets.background, (float)Constants::ScreenWidth)};
    Rectangle destBackground {0.0f, 0.0f, (float)Constants::ScreenWidth, backgroundHeight};
    drawTexture(assets.background, destBackground, false);

    // desenha a bancada
    float counterHeight {heightFromWidth(assets.counter, (float)Constants::ScreenWidth)};
    float posYCounter {backgroundHeight - counterHeight};
    Rectangle destCounter {0.0f, posYCounter, (float)Constants::ScreenWidth, counterHeight};
    drawTexture(assets.counter, destCounter, false);
}

void drawPlates(const Game& game){
    float height {heightFromWidth(game.assets.gameplayAssets.plate, game.buttons.gameplayButtons.plates[0].bounds.width)};
    for (int i {0} ; i < Plates::Count ; ++i){
        const Rectangle& bounds {game.buttons.gameplayButtons.plates[i].bounds};
        Rectangle dest {bounds.x, bounds.y + bounds.height - height, bounds.width, height};
        drawTexture(game.assets.gameplayAssets.plate, dest, false);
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

/* Funções auxiliares lógicas */
bool isUnlimited(int counterTop){
    return counterTop == CounterTops::Lettuce || counterTop == CounterTops::Pickles;
}