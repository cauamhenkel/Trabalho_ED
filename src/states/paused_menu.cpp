#include "paused_menu.hpp"

/* Funções lógicas */
void initializePauseMenuButtons(Button buttons[], PausedMenuAssets& assets){
    float center {Constants::ScreenWidth / 2.0f};
    float initPosY {Constants::YUnit * 50};
    float accY {0};
    float yMargin {Constants::YUnit * 3};
    float width {Constants::XUnit * 30};

    for (int i {0} ; i < PMButtons::Count ; ++i){
        float height {heightFromWidth(assets.buttons[i].normal, width)};
        float posY {initPosY + accY};
        
        accY += height + yMargin;
        buttons[i].bounds = {center - width / 2.0f, posY, width, height};
    }
}

void processPausedMenu(Game& game){
    Button* buttons {game.buttons.pausedMenuButtons};

    updateButtons(buttons, PMButtons::Count);

    if (buttons[PMButtons::ReturnToGame].isClicked()){
        changeGameState(game, GameState::InGame);
    }
    if (buttons[PMButtons::ReturnToMenu].isClicked()){
        changeGameState(game, GameState::PerformanceReport);
        game.performanceReportInfo.editingName = false;
        game.performanceReportInfo.name.clear();
        game.performanceReportInfo.timeAccumulator = 0.0f;
    }
    if (buttons[PMButtons::Exit].isClicked()){
        game.exitGame = true;
    }
}

/* Funções gráficas */
void initializePausedMenuAssets(PausedMenuAssets& assets){
    std::string path {"assets/paused_menu_assets/sprites/"};

    assets.buttons[PMButtons::ReturnToGameTex].normal = LoadTexture((path + "Return_to_game.png").c_str());
    assets.buttons[PMButtons::ReturnToGameTex].hovered = LoadTexture((path + "Hovered_return_to_game.png").c_str());
    assets.buttons[PMButtons::ReturnToGameTex].pressed = LoadTexture((path + "Pressed_return_to_game.png").c_str());
    assets.buttons[PMButtons::ReturnToMenuTex].normal = LoadTexture((path + "Return_to_menu.png").c_str());
    assets.buttons[PMButtons::ReturnToMenuTex].hovered = LoadTexture((path + "Hovered_return_to_menu.png").c_str());
    assets.buttons[PMButtons::ReturnToMenuTex].pressed = LoadTexture((path + "Pressed_return_to_menu.png").c_str());
    assets.buttons[PMButtons::ExitTex].normal = LoadTexture((path + "Exit.png").c_str());
    assets.buttons[PMButtons::ExitTex].hovered = LoadTexture((path + "Hovered_exit.png").c_str());
    assets.buttons[PMButtons::ExitTex].pressed = LoadTexture((path + "Pressed_exit.png").c_str());
}

void drawPausedMenu(const Game& game){
    const GeneralAssets& gAssets {game.assets.generalAssets};
    const PausedMenuAssets& assets {game.assets.pausedMenuAssets};

    // desenhando o fundo
    drawTexture(gAssets.menuBackground, {0, 0, Constants::ScreenWidth, Constants::ScreenHeight}, false);
    // desenhando o titulo
    drawTitle(gAssets.title, true);
    
    static constexpr int texOf[]{
        PMButtons::ReturnToGameTex,
        PMButtons::ReturnToMenuTex,
        PMButtons::ExitTex
    };
    drawButtons(game.buttons.pausedMenuButtons, assets.buttons, texOf, PMButtons::CountTex);
}

void unloadPausedMenuAssets(PausedMenuAssets& assets){
    for (int i {0} ; i < PMButtons::CountTex ; ++i){
        UnloadTexture(assets.buttons[i].normal);
        UnloadTexture(assets.buttons[i].hovered);
        UnloadTexture(assets.buttons[i].pressed);
    }
}