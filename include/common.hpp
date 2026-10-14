#ifndef COMMON_HPP
#define COMMON_HPP

#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "avl.hpp"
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

struct Enums{
    GameState gameState {GameState::MainMenu};
    MainMenuSelection mainMenuSelection {MainMenuSelection::None};
};

struct AssetsMainMenu{

};

struct AssetsGameplay{
    Texture2D topBread {};
    Texture2D bottomBread {};
    Texture2D ketchup {};
    Texture2D mustard {};
    Texture2D pickles {};
    Texture2D lettuce {};
    Texture2D swissCheese {};
    Texture2D cheddarCheese {};
    Texture2D onion {};
    Texture2D tomato {};
    Texture2D cookedHamburguerMeat {};
    Texture2D rawHamburguerMeat {};
    Texture2D friedEgg {};
    Texture2D bacon {};
};

struct Assets{
    AssetsMainMenu assetsMainMenu {};
    AssetsGameplay assetsGameplay {};
};

struct GameData{
    NodeAvl* orders {};
};

struct Game{
    Enums enums {};
    Assets assets {};
    GameData gameData {};
    bool exitGame {false};
};

#endif
