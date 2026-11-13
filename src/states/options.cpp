#include "options.hpp"

/* Funções lógicas */
void initializeOptionsButtons(Button& button, OptionsAssets& assets){
    float height {Constants::YUnit * 12};
    float center {Constants::ScreenWidth / 2.0f};
    float posY {Constants::YUnit * 82};

    float width {widthFromHeight(assets.returnToMenuButton.normal, height)};
    button.bounds = {center - width / 2.0f, posY, width, height};
}

void processOptions(Game& game){
    Button& button {game.buttons.optionsButton};
    button.update();

    if (button.isClicked()){
        game.gameState = GameState::MainMenu;
    }
}

/* Funções gráficas */
void initializeOptionsAssets(OptionsAssets& assets){
    std::string path {"../assets/options_assets/sprites/"};

    assets.backgroundText = LoadTexture((path + "Background_text.png").c_str());
    assets.returnToMenuButton.normal = LoadTexture((path + "Return_to_menu.png").c_str());
    assets.returnToMenuButton.hovered = LoadTexture((path + "Hovered_return_to_menu.png").c_str());
    assets.returnToMenuButton.pressed = LoadTexture((path + "Pressed_return_to_menu.png").c_str());
}

void drawOptions(const Game& game){
    const GeneralAssets& gAssets {game.assets.generalAssets};
    const OptionsAssets& assets {game.assets.optionsAssets};

    drawTexture(gAssets.menuBackground, {0.0f, 0.0f, Constants::ScreenWidth, Constants::ScreenHeight});

    float width {Constants::XUnit * 40};
    Rectangle textDest {Constants::ScreenWidth / 2.0f - width / 2.0f, Constants::YUnit * 30, width, heightFromWidth(assets.backgroundText, width)};
    drawTexture(assets.backgroundText, textDest);

    Texture2D buttonTex {getButtonTex(game.buttons.optionsButton, game.assets.optionsAssets.returnToMenuButton)};
    drawTexture(buttonTex, game.buttons.optionsButton.bounds);
}

void unloadOptionsAssets(OptionsAssets& assets){
    UnloadTexture(assets.backgroundText);
    UnloadTexture(assets.returnToMenuButton.normal);
    UnloadTexture(assets.returnToMenuButton.hovered);
    UnloadTexture(assets.returnToMenuButton.pressed);
}