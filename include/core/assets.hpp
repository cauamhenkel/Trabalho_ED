#ifndef ASSETS_HPP
#define ASSETS_HPP

#include "common.hpp"
#include "buttons.hpp"

namespace IngredientsTex{
    enum Tex{
        TopBread,
        BottomBread,
        KetchupBottle,
        Ketchup,
        MustardBottle,
        Mustard,
        Lettuce,
        Pickles,
        SwissBlock,
        SwissCheese,
        CheddarBlock,
        CheddarCheese,
        Onion,
        OnionSlice,
        Tomato,
        TomatoSlice,
        RawMeat,
        HalfCookedMeat,
        HalfCookedFlippedMeat,
        CookedMeat,
        BurntMeat,
        RottenMeat,
        Egg,
        RawEgg,
        FriedEgg,
        BurntFriedEgg,
        RottenFriedEgg,
        RawBacon,
        Bacon,
        BurntBacon,
        RottenBacon,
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

namespace BigCounterTopsTex{
    enum Tex{
        SwissBlock,
        CheddarBlock,
        Onion,
        Tomato,
        Count
    };
}

namespace CursorsTex{
    enum Tex{
        Cursor,
        Hand,
        Spatula,
        Knife,
        Count
    };
}

/* Structs para assets */
struct ButtonTextures{
    Texture2D normal {};
    Texture2D hovered {};
    Texture2D pressed {};
};

struct ClientTextures{
    Texture2D normal {};
    Texture2D happy {};
    Texture2D angry {};
};

struct IngResize{
    float widthScale {0.8f};       // fração da largura do prato (picles, por exemplo, < 1)
    float step {0.2f};             // fração da altura desenhada que a próxima camada sobe
    float heightAdjustment {0.0f}; // um valor a ser somado ou subtraído da altura para corrigir algumas coisas
};

struct GeneralAssets{
    Texture2D cursors[CursorsTex::Count] {};
    Texture2D menuBackground {};
    Texture2D title {};

    Font font {};
};

struct GameplayAssets{
    Texture2D arrow {};
    Texture2D background {};
    Texture2D counter {};
    Texture2D plate {};
    Texture2D trash {};
    Texture2D wallBackground {};
    
    Texture2D bell {};
    Texture2D speechBubble {};
    ClientTextures clients[Clients::Count] {};
    
    Texture2D breads[Breads::Count] {};
    Texture2D ingredients[IngredientsTex::Count] {};
    IngResize ingResizes[IngredientsTex::Count] {};
    Texture2D counterTops[CounterTopsTex::Count] {};

    // tela da esquerda
    Texture2D griddle {};
    Texture2D hightlight {};
    Texture2D spatulaHolder {};
    ButtonTextures fridges[Perishables::Count] {};

    // tela da direita
    Texture2D bigCounterTops[BigCounterTopsTex::Count] {};
    Texture2D board {};
    Texture2D knifeHolder {};
};

struct MainMenuAssets{
    ButtonTextures buttons[MMButtons::CountTex] {};
};

struct PausedMenuAssets{
    ButtonTextures buttons[PMButtons::CountTex] {};
};

struct HowToPlayAssets{
    Texture2D backgroundText {};
    ButtonTextures returnToMenuButton {};
};

struct HistoryAssets{
    Texture2D namesBackground {};
    ButtonTextures buttons[HistoryButtons::CountTex] {};
};

struct OptionsAssets{
    Texture2D backgroundText {};
    ButtonTextures returnToMenuButton {};
};

struct CreditsAssets{
    Texture2D backgroundText {};
    ButtonTextures returnToMenuButton {};
};

struct PerformanceReportAssets{
    Texture2D backgroundText {};
    Texture2D nameEntryButton {};
};

/* Funções auxiliares */
float widthFromHeight(Texture2D tex, float height);
float heightFromWidth(Texture2D tex, float width);

IngredientsTex::Tex getIngredientTexId(Ingredient ing);
Texture2D getButtonTex(const Button& button, const ButtonTextures& tex);
Texture2D getClientTex(const Client& client, const ClientTextures& tex);
Texture2D getIngredientTex(const Texture2D textures[], Ingredient ing);
Texture2D getCounterTopTex(const Texture2D textures[], int numElements, int id);

void drawTexture(Texture2D tex, Rectangle dest, bool centered = false, bool reverse = false);
void drawButtons(const Button* buttons, const ButtonTextures* texs, const int* texOf, int count);

void drawIngredient(const Texture2D textures[], Ingredient ing, Vector2 pos, float width);
void drawArrow(const Texture2D tex, bool reverse);

void drawTitle(Texture2D titleTex, bool centerOfScreen = false);

#endif