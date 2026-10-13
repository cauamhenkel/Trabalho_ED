#ifndef COMMON_HPP
#define COMMON_HPP

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "raylib.h"

namespace Game{
    inline constexpr int Fps {60};
    inline constexpr int ScreenWidth {600};
    inline constexpr int ScreenHeight {600};
}

enum class GameState{
    InGame,
    InMenu
};

enum class MenuState{
    MainMenu,
    PauseMenu,
    None
};

enum class MainMenuSelection{
    NewGame,
    HowToPlay,
    Historic
    None
};

struct Enums{
    GameState gameState {GameState::InMenu};
    MenuState menuState {MenuState::MainMenu};
    MainMenuSelection mainMenuSelection {MainMenuSelection::None};
};

struct AssetsMenu{

};

struct Assets{
    
};

struct Order{
    int code {};
    std::string order {};
};

struct GameData{
    NodeAvl orders {};
};

struct Game{
    Enums enums {};
    Assets assets {};
    GameData gameData {};
};

#endif
