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
        TomatoSlice,
        RawMeat,
        HalfCookedMeat,
        HalfCookedFlippedMeat,
        CookedMeat,
        Egg,
        RawEgg,
        FriedEgg,
        Bacon,
        Count
    };
}

namespace CounterTopsTex{
    enum Tex{
        Empty,
        Lettuce,
        Pickles,
        HalfSwissCheese,
        FullSwissCheese,
        HalfCheddarCheese,
        FullCheddarCheese,
        HalfOnion,
        FullOnion,
        HalfTomato,
        FullTomato,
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
    Texture2D arrow {};
    Texture2D background {};
    Texture2D counter {};
    Texture2D plate {};

    Texture2D ingredients [IngredientsTex::Count] {};
    Texture2D counterTops [CounterTopsTex::Count] {};
};

struct MainMenuAssets{
    Texture2D background {};
    Texture2D title {};
    
    ButtonTextures buttons [MMButtons::CountTex] {};
};

struct PausedMenuAssets{
    ButtonTextures buttons [PMButtons::CountTex] {};
};

/* Funções auxiliares */
float widthFromHeight(Texture2D tex, float height);
float heightFromWidth(Texture2D tex, float width);

void drawTexture(Texture2D tex, Rectangle dest, bool centered);
void drawButtons(const Button* buttons, const ButtonTextures* texs, const int* texOf, int count);

#endif