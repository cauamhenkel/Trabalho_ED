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

enum class GameState{
    InGame,
    MainMenu,
    PauseMenu,
    HowToPlay,
    Historic
};

enum class MainMenuSelection{
    NewGame,
    HowToPlay,
    Historic,
    Exit,
    None
};

/* Structs básicas para o jogo (ingredientes, pedidos, pessoas, etc) */

struct Order{
    int code {};
    std::string order {};
};

#endif
