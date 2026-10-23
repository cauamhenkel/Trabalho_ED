#ifndef ASSETS_HPP
#define ASSETS_HPP

#include "common.hpp"
#include "buttons.hpp"

namespace IngredientsTex{
    enum Tex{
        TopBread,
        BottomBread,
        Ketchup,
        Mustard,
        Pickles,
        Lettuce,
        SwissCheese,
        CheddarCheese,
        Onion,
        Tomato,
        CookedBurgerMeat,
        RawBurgerMeat,
        FriedEgg,
        Bacon,
        Count
    };
}

/* Structs para assets */
struct ButtonTextures{
    Texture2D normal {};
    Texture2D hovered {};
};

struct GeneralAssets{
    Texture2D cursor {};
};

struct GameplayAssets{
    Texture2D ingredients [IngredientsTex::Count] {};
};

struct MainMenuAssets{
    Texture2D background {};
    Texture2D title {};
    
    ButtonTextures buttons [MMButtons::CountTex] {};
};

struct PausedMenuAssets{
    ButtonTextures buttons [PMButtons::CountTex] {};
};

#endif