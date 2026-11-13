#include "assets.hpp"

/* Funções auxiliares */
float widthFromHeight(Texture2D tex, float height){
    return height * (float)tex.width / (float)tex.height;
}

float heightFromWidth(Texture2D tex, float width){
    return width * (float)tex.height / (float)tex.width;
}

Texture2D getButtonTex(const Button& button, const ButtonTextures& tex){
    if (button.pressed){
        return tex.pressed;
    }
    else if (button.hovered){
        return tex.hovered;
    }
    else{
        return tex.normal;
    }
}

Texture2D getClientTex(const Client& client, const ClientTextures& tex){
    // se tem algum tempo de quando foi entregue então foi entregue
    if (client.timeOfDeliver > 0){
        return tex.happy;
    }
    else if (client.patience <= Constants::PatianceForRage){
        return tex.angry;
    }
    return tex.normal;
}

IngredientsTex::Tex getIngredientTexId(Ingredient ing){
    switch (ing.ingredient){
    case Ingredients::TopBread:
        return IngredientsTex::TopBread;
    
    case Ingredients::BottomBread:
        return IngredientsTex::BottomBread;

    case Ingredients::Ketchup:
        switch (ing.state){
        case IngredientState::Bottle:
            return IngredientsTex::KetchupBottle;
        case IngredientState::Prepared:
            return IngredientsTex::Ketchup;
        }
        break;

    case Ingredients::Mustard:
        switch (ing.state){
        case IngredientState::Bottle:
            return IngredientsTex::MustardBottle;
        case IngredientState::Prepared:
            return IngredientsTex::Mustard;
        }
        break;

    case Ingredients::Lettuce:
        return IngredientsTex::Lettuce;

    case Ingredients::Pickles:
        return IngredientsTex::Pickles;
    

    case Ingredients::SwissCheese:
        switch(ing.state){
        case IngredientState::NeedPreparation:
            return IngredientsTex::SwissBlock;
        case IngredientState::Prepared:
            return IngredientsTex::SwissCheese;
        }
        break;
    
    case Ingredients::CheddarCheese:
        switch(ing.state){
        case IngredientState::NeedPreparation:
            return IngredientsTex::CheddarBlock;
        case IngredientState::Prepared:
            return IngredientsTex::CheddarCheese;
        }
        break;
    
    case Ingredients::Onion:
        switch (ing.state){
        case IngredientState::NeedPreparation:
            return IngredientsTex::Onion;
        case IngredientState::Prepared:
            return IngredientsTex::OnionSlice;
        }

    case Ingredients::Tomato:
        switch (ing.state){
        case IngredientState::NeedPreparation:
            return IngredientsTex::Tomato;
        case IngredientState::Prepared:
            return IngredientsTex::TomatoSlice;
        }
        break;

    case Ingredients::BurgerMeat:
        switch (ing.state){
        case IngredientState::NeedPreparation:
            return IngredientsTex::RawMeat;
        case IngredientState::HalfPrepared:
            return IngredientsTex::HalfCookedMeat;
        case IngredientState::HalfPreparedFlipped:
            return IngredientsTex::HalfCookedFlippedMeat;
        case IngredientState::Prepared:
            return IngredientsTex::CookedMeat;
        case IngredientState::Burnt:
            return IngredientsTex::BurntMeat;
        case IngredientState::Rotten:
            return IngredientsTex::RottenMeat;
        }
        break;

    case Ingredients::FriedEgg:
        switch (ing.state){
        case IngredientState::NeedPreparation:
            return IngredientsTex::Egg;
        case IngredientState::HalfPrepared:
            return IngredientsTex::RawEgg;
        case IngredientState::Prepared:
            return IngredientsTex::FriedEgg;
        case IngredientState::Burnt:
            return IngredientsTex::BurntFriedEgg;
        case IngredientState::Rotten:
            return IngredientsTex::RottenFriedEgg;
        }
        break;
    
    case Ingredients::Bacon:
        switch (ing.state){
        case IngredientState::NeedPreparation:
            return IngredientsTex::RawBacon;
        case IngredientState::Prepared:
            return IngredientsTex::Bacon;
        case IngredientState::Burnt:
            return IngredientsTex::BurntBacon;
        case IngredientState::Rotten:
            return IngredientsTex::RottenBacon;
        }
        break;

    default:
        // Caso de merda por enquanto devolve um pão
        return IngredientsTex::TopBread;
    }
    return IngredientsTex::TopBread;
}

Texture2D getIngredientTex(const Texture2D textures[], Ingredient ing){
    return textures[getIngredientTexId(ing)];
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

void drawTexture(Texture2D tex, Rectangle dest, bool centered, bool reverse){
    Rectangle src = {0.0f, 0.0f, (float)tex.width, (float)tex.height};
    if (reverse){
        src.width *= -1;
    }

    Vector2 origin {0.0f, 0.0f};
    if (centered){
        origin = {dest.width / 2.0f, dest.height / 2.0f};
    }

    DrawTexturePro(tex, src, dest, origin, 0.0f, WHITE);
}

void drawButtons(const Button* buttons, const ButtonTextures* texs, const int* texOf, int count){
    // Basicamente essa função precisa receber um vetor que transforma um indice Id em um indice Tex, ambos geralmente vindo do mesmo namespace
    // Isso é feito para que Ids diferentes possam ter a mesma textura e ambos os vetores possam ter tamanhos diferentes 
    // Tambem é feito para poder dar nomes diferentes para cada botao/textura
    for (int i {0} ; i < count ; ++i){
        drawTexture(getButtonTex(buttons[i], texs[texOf[i]]), buttons[i].bounds);
    }
}

void drawIngredient(const Texture2D textures[], Ingredient ing, Vector2 pos, float width){
    Texture2D tex {getIngredientTex(textures, ing)};
    float height {heightFromWidth(tex, width)};
    Rectangle dest {pos.x, pos.y, width, height};

    drawTexture(tex, dest, true, false);
}

void drawArrow(const Texture2D tex, bool reverse){
    float arrowHeight {heightFromWidth(tex, (float)Constants::XUnit * 5)};
    float posY {Constants::ScreenHeight / 2.0f - arrowHeight / 2.0f};
    float xMargin {(float)Constants::XUnit};

    Rectangle dest {};
    if (reverse){
        dest = {(float)Constants::ScreenWidth - (float)Constants::XUnit * 5 - xMargin, posY, (float)Constants::XUnit * 5, arrowHeight};
    }
    else{
        dest = {xMargin, posY, (float)Constants::XUnit * 5, arrowHeight};
    }
    drawTexture(tex, dest, false, reverse);
}

void drawTitle(Texture2D titleTex, bool centerOfScreen){
    constexpr float period {5.3f};                  // segundos por ciclo (o seu atual dura ~5,3 s a 60 FPS)
    constexpr float maxAngle {4.0f};                // graus
    const float maxGrow {Constants::YUnit * 2.4f};  // equivale aos ±16 px, mas escala com a tela

    const float s {std::sin(2.0f * PI * (float)GetTime() / period)};   // varia de -1 a 1

    const float height {Constants::YUnit * 30 + maxGrow * s};
    const float width {widthFromHeight(titleTex, height)};

    Rectangle dest {};
    if (centerOfScreen){
        dest = {Constants::ScreenWidth / 2.0f, Constants::YUnit * 20, width, height};
    }
    else{
        dest = {Constants::XUnit * 25, Constants::YUnit * 20, width, height};
    }

    Vector2 origin {width / 2.0f, height / 2.0f};
    DrawTexturePro(titleTex, {0.0f, 0.0f, (float)titleTex.width, (float)titleTex.height}, dest, origin, (-maxAngle * s), WHITE);
}