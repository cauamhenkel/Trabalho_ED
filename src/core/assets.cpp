#include "assets.hpp"

/* Funções auxiliares */
float widthFromHeight(Texture2D tex, float height){
    return height * (float)tex.width / (float)tex.height;
}

float heightFromWidth(Texture2D tex, float width){
    return width * (float)tex.height / (float)tex.width;
}

Texture2D getIngredientTex(const Texture2D textures[], Ingredient ing){
    switch (ing.ingredient){
    case Ingredients::TopBread:
        return textures[IngredientsTex::TopBread];
    
    case Ingredients::BottomBread:
        return textures[IngredientsTex::BottomBread];

    case Ingredients::Ketchup:
        switch (ing.state){
        case IngredientState::Bottle:
            return textures[IngredientsTex::KetchupBottle];
        case IngredientState::Prepared:
            return textures[IngredientsTex::Ketchup];
        }

    case Ingredients::Mustard:
        switch (ing.state){
        case IngredientState::Bottle:
            return textures[IngredientsTex::MustardBottle];
        case IngredientState::Prepared:
            return textures[IngredientsTex::Mustard];
        }

    case Ingredients::Lettuce:
        return textures[IngredientsTex::Lettuce];

    case Ingredients::Pickles:
        return textures[IngredientsTex::Pickles];
    

    case Ingredients::SwissCheese:
        switch(ing.state){
        case IngredientState::NeedPreparation:
            return textures[IngredientsTex::SwissBlock];
        case IngredientState::Prepared:
            return textures[IngredientsTex::SwissCheese];
        }
    
    case Ingredients::CheddarCheese:
        switch(ing.state){
        case IngredientState::NeedPreparation:
            return textures[IngredientsTex::CheddarBlock];
        case IngredientState::Prepared:
            return textures[IngredientsTex::CheddarCheese];
        }
    
    case Ingredients::Onion:
        return textures[IngredientsTex::OnionSlice];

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
        case IngredientState::HalfPrepared:
            return textures[IngredientsTex::HalfCookedMeat];
        case IngredientState::HalfPreparedFlipped:
            return textures[IngredientsTex::HalfCookedFlippedMeat];
        case IngredientState::Prepared:
            return textures[IngredientsTex::CookedMeat]; 
        }

    case Ingredients::FriedEgg:
        switch (ing.state){
        case IngredientState::NeedPreparation:
            return textures[IngredientsTex::Egg];
        case IngredientState::HalfPrepared:
            return textures[IngredientsTex::RawEgg];
        case IngredientState::Prepared:
            return textures[IngredientsTex::FriedEgg];
        }

    default:
        // Caso de merda por enquanto devolve um pão
        return textures[IngredientsTex::TopBread];
    }
}

Texture2D getCounterTopTex(const Texture2D textures[], int numElements, int id){
    if (numElements <= 0 && id != CounterTops::Lettuce && id != CounterTops::Pickles){
        return textures[CounterTopsTex::Empty];
    }
    switch (id){
    case CounterTops::Lettuce:
        return textures[CounterTopsTex::Lettuce];
    
    case CounterTops::Pickles:
        return textures[CounterTopsTex::Pickles];

    case CounterTops::SwissCheese:
        if (numElements < 5){
            return textures[CounterTopsTex::HalfSwissCheese];
        }
        return textures[CounterTopsTex::FullSwissCheese];

    case CounterTops::CheddarCheese:
        if (numElements < 5){
            return textures[CounterTopsTex::HalfCheddarCheese];
        }
        return textures[CounterTopsTex::FullCheddarCheese];

    case CounterTops::Onion:
        if (numElements < 5){
            return textures[CounterTopsTex::HalfOnion];
        }
        return textures[CounterTopsTex::FullOnion];

    case CounterTops::Tomato:
        if (numElements < 5){
            return textures[CounterTopsTex::HalfTomato];
        }
        return textures[CounterTopsTex::FullTomato];

    default:
        return textures[CounterTopsTex::Empty];
    }
}

void drawTexture(Texture2D tex, Rectangle dest, bool centered){
    if (centered){
        DrawTexturePro(tex, {0.0f, 0.0f, (float)tex.width, (float)tex.height}, dest, {dest.width / 2.0f, dest.height / 2.0f}, 0.0f, WHITE);
    }
    else{
        DrawTexturePro(tex, {0.0f, 0.0f, (float)tex.width, (float)tex.height}, dest, {0.0f, 0.0f}, 0.0f, WHITE);
    }
}

void drawButtons(const Button* buttons, const ButtonTextures* texs, const int* texOf, int count){
    // Basicamente essa função precisa receber um vetor que transforma um indice Id em um indice Tex, ambos geralmente vindo do mesmo namespace
    // Isso é feito para que Ids diferentes possam ter a mesma textura e ambos os vetores possam ter tamanhos diferentes 
    // Tambem é feito para poder dar nomes diferentes para cada botao/textura
    for (int i {0} ; i < count ; ++i){
        const ButtonTextures& t = texs[texOf[i]];
        drawTexture(buttons[i].hovered ? t.hovered : t.normal, buttons[i].bounds, false);
    }
}

void drawIngredient(const Texture2D textures[], Ingredient ing, Vector2 pos, float width){
    Texture2D tex {getIngredientTex(textures, ing)};
    float height {heightFromWidth(tex, width)};
    Rectangle dest {pos.x, pos.y, width, height};
    Vector2 origin {width / 2.0f, height / 2.0f};

    DrawTexturePro(tex, {0.0f, 0.0f, (float)tex.width, (float)tex.height}, dest, origin, 0.0f, WHITE);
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