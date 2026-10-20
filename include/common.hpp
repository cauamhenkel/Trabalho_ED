#ifndef COMMON_HPP
#define COMMON_HPP

#include <algorithm>
#include <cstddef>
#include <fstream>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

#include "raylib.h"
#include "timer.hpp"

namespace Constants{
    inline constexpr int Fps {60};
    inline constexpr int ScreenWidth {1200};
    inline constexpr int ScreenHeight {675};
    inline constexpr int CursorHeight {Constants::ScreenHeight / 25};
}

namespace Ingredients{
    inline constexpr char TopBread {'z'};
    inline constexpr char Ketchup {'k'};
    inline constexpr char Mustard {'m'};
    inline constexpr char Picles {'p'};
    inline constexpr char Lettuce {'a'};
    inline constexpr char SwissCheese {'s'};
    inline constexpr char CheddarCheese {'q'};
    inline constexpr char Onion {'c'};
    inline constexpr char Tomato {'t'};
    inline constexpr char BurgerMeat {'n'};
    inline constexpr char FriedEgg {'o'};
    inline constexpr char Bacon {'b'};
}

namespace Formatting{
    inline constexpr float ButtonFontSpacing {1.0f};
    // Margens da tela
    inline constexpr int MarginLeft {Constants::ScreenWidth / 32};    // ~25 px
    inline constexpr int MarginBottom {Constants::ScreenHeight / 13};   // ~46 px

    // Tamanho de cada botão
    inline constexpr int ButtonHeight {Constants::ScreenHeight / 10}; // 60 px
    inline constexpr int ButtonFontSize {ButtonHeight / 2};

    // Espaço entre botões
    inline constexpr int ButtonHorizontalGap {Constants::ScreenWidth / 50};   // 16 px
    inline constexpr int ButtonVerticalGap {Constants::ScreenHeight / 40};  // 15 px

    // Grade do menu principal
    inline constexpr int MenuColumns {2};
    inline constexpr int MenuRows {3};

    inline constexpr int MenuGridHeight {MenuRows * ButtonHeight + (MenuRows - 1) * ButtonVerticalGap};
    inline constexpr int MenuGridTopY {Constants::ScreenHeight - MarginBottom - MenuGridHeight};

    // Menu de pausa: pilha vertical centralizada, deixando espaço para a logo em cima
    inline constexpr int PauseMenuRows {3};
    inline constexpr int PauseMenuMarginBottom {Constants::ScreenHeight / 10};   // 60 px

    inline constexpr int PauseMenuStackHeight {PauseMenuRows * ButtonHeight + (PauseMenuRows - 1) * ButtonVerticalGap};  // 210 px
    inline constexpr int PauseMenuTopY {Constants::ScreenHeight - PauseMenuMarginBottom - PauseMenuStackHeight};   // 330 px

    // Área reservada para a logo (do topo da janela até um pouco acima dos botões)
    inline constexpr int PauseLogoAreaBottomY {PauseMenuTopY - ButtonVerticalGap * 2};   // 300 px
}

enum class GameState{
    InGame,
    MainMenu,
    PauseMenu,
    HowToPlay,
    History,
    Options,
    Credits
};

enum class IngredientState{
    NeedPreparation,
    Prepared,
    HalfReady, // pra hamburgueres que precisam ser virados
    HalfReadyFlipped,
    Ready,
    Rotten     // pra quando o perecivel estraga 
};

/* Structs básicas para o jogo (ingredientes, pedidos, pessoas, etc) */

struct Order{
    int code {};
    std::string order {};
};

struct Ingredient{
    char ingredient {};       // Salva qual ingrediente é
    IngredientState state {}; // salva o estado (precisa ser preparado, parcialmente preparado, está pronto, está preparado)
    int remainingTurns {};    // Salva o tempo para estragar se o ingrediente é perecivel
};

struct HistoryEntry{
    std::string name {};
    int points {};
};

#endif
