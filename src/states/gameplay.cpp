#include "gameplay.hpp"

/* Funções lógicas */
void initializeGameplayButtons(Button buttons[], GameplayAssets& assets){

}

void processGameplay(Game& game){
    if (IsKeyPressed(KEY_TAB)){
        game.gameState = GameState::PauseMenu;
    }
    // processa só as coisas dessa tela
    switch (game.gameData.currentScreen){
    case GameplayState::MainScreen:
        processMainScreen(game);
        break;
    case GameplayState::LeftScreen:
        processLeftScreen(game);
        break;
    case GameplayState::RightScreen:
        processRightScreen(game);
        break;
    }
    // calcula todas as coisas de quando se passa um turno
    if (game.gameData.passTurn){

        game.gameData.passTurn = false;
    }
}

void processMainScreen(Game& game){
    // testa para mudar de tela
    if (GetMousePosition().x < Constants::xUnit * 5 && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        game.gameData.currentScreen = GameplayState::LeftScreen;
    }
    if (GetMousePosition().x > Constants::xUnit * 95 && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        game.gameData.currentScreen = GameplayState::RightScreen;
    }
}

void processLeftScreen(Game& game){
    // testa para mudar de tela
    if (GetMousePosition().x > Constants::xUnit * 95 && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        game.gameData.currentScreen = GameplayState::MainScreen;
    }
}

void processRightScreen(Game& game){
    // testa para mudar de tela
    if (GetMousePosition().x < Constants::xUnit * 5 && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        game.gameData.currentScreen = GameplayState::MainScreen;
    }
}

/* Funções gráficas */
void initializeGameplayAssets(GameplayAssets& assets){
    std::string path {"../assets/gameplay_assets/sprites/"};

    assets.arrow = LoadTexture((path + "Arrow.png").c_str());
    assets.background = LoadTexture((path + "Background.png").c_str());
    assets.counter = LoadTexture((path + "Counter.png").c_str());
    assets.plate = LoadTexture((path + "Plate.png").c_str());

    std::string ingPath {"../assets/gameplay_assets/sprites/ingredients/"};

    assets.ingredients[IngredientsTex::TopBread] = LoadTexture((ingPath + "Top_bread.png").c_str());
    assets.ingredients[IngredientsTex::BottomBread] = LoadTexture((ingPath + "Bottom_bread.png").c_str());
    assets.ingredients[IngredientsTex::SwissCheese] = LoadTexture((ingPath + "Swiss_cheese.png").c_str());
    assets.ingredients[IngredientsTex::CheddarCheese] = LoadTexture((ingPath + "Cheddar_cheese.png").c_str());
    assets.ingredients[IngredientsTex::Tomato] = LoadTexture((ingPath + "Tomato.png").c_str());
    assets.ingredients[IngredientsTex::TomatoSlice] = LoadTexture((ingPath + "Tomato_slice.png").c_str());
    assets.ingredients[IngredientsTex::RawMeat] = LoadTexture((ingPath + "Raw_meat.png").c_str());
    assets.ingredients[IngredientsTex::HalfCookedMeat] = LoadTexture((ingPath + "Half_cooked_meat.png").c_str());
    assets.ingredients[IngredientsTex::HalfCookedFlippedMeat] = LoadTexture((ingPath + "Half_cooked_flipped_meat.png").c_str());
    assets.ingredients[IngredientsTex::CookedMeat] = LoadTexture((ingPath + "Cooked_meat.png").c_str());
    assets.ingredients[IngredientsTex::Egg] = LoadTexture((ingPath + "White_egg.png").c_str());
    assets.ingredients[IngredientsTex::RawEgg] = LoadTexture((ingPath + "Raw_egg.png").c_str());
    assets.ingredients[IngredientsTex::FriedEgg] = LoadTexture((ingPath + "Fried_egg.png").c_str());
}

void drawGameplay(const Game& game){
    // processa só as coisas dessa tela
    switch (game.gameData.currentScreen){
    case GameplayState::MainScreen:
        drawMainScreen(game);
        break;
    case GameplayState::LeftScreen:
        drawLeftScreen(game);
        break;
    case GameplayState::RightScreen:
        drawRightScreen(game);
        break;
    }
    // desenha o ingrediente na tela por ultimo
    if (game.gameData.ingredientOnHand.ingredient != Ingredients::None){
        drawIngredient(game.assets.gameplayAssets.ingredients, game.gameData.ingredientOnHand, GetMousePosition(), (float)Constants::yUnit * 8);
    }
}

void drawMainScreen(const Game& game){
    drawBackground(game);
    drawPlates(game);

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
    drawTexture(assets.background, destBackground);

    // desenha a bancada
    float counterHeight {heightFromWidth(assets.counter, (float)Constants::ScreenWidth)};
    float posYCounter {backgroundHeight - counterHeight};
    Rectangle destCounter {0.0f, posYCounter, (float)Constants::ScreenWidth, counterHeight};
    drawTexture(assets.counter, destCounter);
}

void drawPlates(const Game& game){

}

void drawLeftScreen(const Game& game){
    // desenha a seta para mudar de tela
    if (GetMousePosition().x > Constants::xUnit * 95){
        drawArrow(game.assets.gameplayAssets.arrow, true);
    }
}

void drawRightScreen(const Game& game){
    // desenha a seta para mudar de tela
    if (GetMousePosition().x < Constants::xUnit * 5){
        drawArrow(game.assets.gameplayAssets.arrow, false);
    }
}

void unloadGameplayAssets(GameplayAssets& assets){
    UnloadTexture(assets.arrow);
    UnloadTexture(assets.background);
    UnloadTexture(assets.counter);
    UnloadTexture(assets.plate);

    for (int i {0} ; i < IngredientsTex::Count ; ++i){
        UnloadTexture(assets.ingredients[i]);
    }
}

/* Funções auxliares gráficas */
void drawIngredient(const Texture2D textures[], Ingredient ing, Vector2 pos, float height){
    Texture2D tex {getIngredientTex(textures, ing)};
    float width {widthFromHeight(tex, height)};
    Rectangle dest {pos.x, pos.y, width, height};
    Vector2 origin {width / 2.0f, height / 2.0f};

    DrawTexturePro(tex, {0.0f, 0.0f, (float)tex.width, (float)tex.height}, dest, origin, 0.0f, WHITE);
}

Texture2D getIngredientTex(const Texture2D textures[], Ingredient ing){
    switch (ing.ingredient){
    case Ingredients::TopBread:
        return textures[IngredientsTex::TopBread];
    
    case Ingredients::SwissCheese:
        return textures[IngredientsTex::SwissCheese];
    
    case Ingredients::CheddarCheese:
        return textures[IngredientsTex::CheddarCheese];
    
    case Ingredients::Tomato:
        switch (ing.state){
        case IngredientState::NeedPreparation:
            return textures[IngredientsTex::Tomato];
        case IngredientState::Prepared:
            return textures[IngredientsTex::TomatoSlice];
        }

    case Ingredients::BurgerMeat:
        switch (ing.state){
        case IngredientState::NeedPreparation:
            return textures[IngredientsTex::RawMeat];
        case IngredientState::HalfReady:
            return textures[IngredientsTex::HalfCookedMeat];
        case IngredientState::HalfReadyFlipped:
            return textures[IngredientsTex::HalfCookedFlippedMeat];
        case IngredientState::Ready:
            return textures[IngredientsTex::CookedMeat]; 
        }

    case Ingredients::FriedEgg:
        switch (ing.state){
        case IngredientState::NeedPreparation:
            return textures[IngredientsTex::Egg];
        case IngredientState::HalfReady:
            return textures[IngredientsTex::RawEgg];
        case IngredientState::Ready:
            return textures[IngredientsTex::FriedEgg];
        }

    case Ingredients::BottomBread:
        return textures[IngredientsTex::BottomBread];

    default:
        // Caso de merda por enquanto devolve um pão
        return textures[IngredientsTex::TopBread];
    }
}

void drawArrow(const Texture2D tex, bool reverse){
    float arrowHeight {heightFromWidth(tex, (float)Constants::xUnit * 5)};
    float posY {Constants::ScreenHeight / 2.0f - arrowHeight / 2.0f};
    float xMargin {(float)Constants::xUnit};

    if (reverse){
        Rectangle dest {(float)Constants::ScreenWidth - (float)Constants::xUnit * 5 - xMargin, posY, (float)Constants::xUnit * 5, arrowHeight};
        DrawTexturePro(tex, {0.0f, 0.0f, -(float)tex.width, (float)tex.height}, dest, {0.0f, 0.0f}, 0.0f, WHITE);
    }
    else{
        Rectangle dest {xMargin, posY, (float)Constants::xUnit * 5, arrowHeight};
        DrawTexturePro(tex, {0.0f, 0.0f, (float)tex.width, (float)tex.height}, dest, {0.0f, 0.0f}, 0.0f, WHITE);
    }
}