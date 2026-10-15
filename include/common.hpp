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
    inline constexpr int ScreenWidth {800};
    inline constexpr int ScreenHeight {600};
}

namespace Formatting{
    // Margens da tela
    inline constexpr int MarginLeft   {Constants::ScreenWidth / 32};    // ~25 px
    inline constexpr int MarginBottom {Constants::ScreenHeight / 13};   // ~46 px

    // Tamanho de cada botão
    inline constexpr int ButtonHeight {Constants::ScreenHeight / 10};   // 60 px
    inline constexpr int ButtonFontSize {ButtonHeight / 2};

    // Espaço entre botões
    inline constexpr int ButtonHorizontalGap {Constants::ScreenWidth / 50};   // 16 px
    inline constexpr int ButtonVerticalGap   {Constants::ScreenHeight / 40};  // 15 px

    // Grade do menu principal
    inline constexpr int MenuColumns {2};
    inline constexpr int MenuRows    {3};

    inline constexpr int MenuGridHeight {MenuRows * ButtonHeight + (MenuRows - 1) * ButtonVerticalGap};
    inline constexpr int MenuGridTopY   {Constants::ScreenHeight - MarginBottom - MenuGridHeight};
}

enum class GameState{
    InGame,
    MainMenu,
    PauseMenu,
    HowToPlay,
    Historic,
    Options,
    Credits
};

/* Structs básicas para o jogo (ingredientes, pedidos, pessoas, etc) */

struct Order{
    int code {};
    std::string order {};
};

#endif
