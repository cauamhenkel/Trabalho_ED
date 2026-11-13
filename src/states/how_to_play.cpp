#include "how_to_play.hpp"

/* Funções lógicas */
void initializeHowToPlayButtons(Button& button, HowToPlayAssets& assets){
    float height {Constants::YUnit * 12};
    float center {Constants::ScreenWidth / 2.0f};
    float posY {Constants::YUnit * 82};

    float width {widthFromHeight(assets.returnToMenuButton.normal, height)};
    button.bounds = {center - width / 2.0f, posY, width, height};
}

void processHowToPlay(Game& game){
    Button& button {game.buttons.howToPlayButton};
    button.update();

    if (button.isClicked()){
        game.gameState = GameState::MainMenu;
    }
}

/* Funções gráficas */
void initializeHowToPlayAssets(HowToPlayAssets& assets){
    std::string path {"../assets/how_to_play_assets/sprites/"};

    assets.backgroundText = LoadTexture((path + "Background_text.png").c_str());
    assets.returnToMenuButton.normal = LoadTexture((path + "Return_to_menu.png").c_str());
    assets.returnToMenuButton.hovered = LoadTexture((path + "Hovered_return_to_menu.png").c_str());
    assets.returnToMenuButton.pressed = LoadTexture((path + "Pressed_return_to_menu.png").c_str());
}

void drawHowToPlay(const Game& game){
    const GeneralAssets& gAssets {game.assets.generalAssets};
    const HowToPlayAssets& assets {game.assets.howToPlayAssets};

    drawTexture(gAssets.menuBackground, {0.0f, 0.0f, Constants::ScreenWidth, Constants::ScreenHeight});

    float width {Constants::XUnit * 95};
    float height {heightFromWidth(assets.backgroundText, width)};
    Rectangle dest {Constants::ScreenWidth / 2.0f, Constants::ScreenHeight / 2.0f, width, height};
    drawTexture(assets.backgroundText, dest, true);

    Texture2D buttonTex {getButtonTex(game.buttons.howToPlayButton, assets.returnToMenuButton)};
    drawTexture(buttonTex, game.buttons.howToPlayButton.bounds);
}

void unloadHowToPlayAssets(HowToPlayAssets& assets){
    UnloadTexture(assets.backgroundText);
    UnloadTexture(assets.returnToMenuButton.normal);
    UnloadTexture(assets.returnToMenuButton.hovered);
    UnloadTexture(assets.returnToMenuButton.pressed);
}