#include "gameplay.hpp"

/* Funções lógicas */
void initializeGameplayButtons(Button buttons[], GameplayAssets& assets){

}

void processGameplay(Game& game){
    if (IsKeyPressed(KEY_TAB)){
        game.gameState = GameState::PauseMenu;
    }
}

/* Funções gráficas */
void initializeGameplayAssets(GameplayAssets& assets){
    std::string path {"../assets/gameplay_assets/sprites/"};

    assets.ingredients[IngredientsTex::TopBread] = LoadTexture((path + "Top_bread.png").c_str());
    assets.ingredients[IngredientsTex::BottomBread] = LoadTexture((path + "Bottom_bread.png").c_str());
    assets.ingredients[IngredientsTex::SwissCheese] = LoadTexture((path + "Swiss_cheese.png").c_str());
    assets.ingredients[IngredientsTex::CheddarCheese] = LoadTexture((path + "Cheddar_cheese.png").c_str());
    assets.ingredients[IngredientsTex::Tomato] = LoadTexture((path + "Tomato.png").c_str());
    assets.ingredients[IngredientsTex::TomatoSlice] = LoadTexture((path + "Tomato_slice.png").c_str());
    assets.ingredients[IngredientsTex::RawMeat] = LoadTexture((path + "Raw_meat.png").c_str());
    assets.ingredients[IngredientsTex::HalfCookedMeat] = LoadTexture((path + "Half_cooked_meat.png").c_str());
    assets.ingredients[IngredientsTex::HalfCookedFlippedMeat] = LoadTexture((path + "Half_cooked_flipped_meat.png").c_str());
    assets.ingredients[IngredientsTex::CookedMeat] = LoadTexture((path + "Cooked_meat.png").c_str());
    assets.ingredients[IngredientsTex::Egg] = LoadTexture((path + "White_egg.png").c_str());
    assets.ingredients[IngredientsTex::RawEgg] = LoadTexture((path + "Raw_egg.png").c_str());
    assets.ingredients[IngredientsTex::FriedEgg] = LoadTexture((path + "Fried_egg.png").c_str());
}

void drawGameplay(const Game& game){

}

void unloadGameplayAssets(GameplayAssets& assets){
    for (int i {0} ; i < IngredientsTex::Count ; ++i){
        UnloadTexture(assets.ingredients[i]);
    }
}