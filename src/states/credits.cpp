#include "credits.hpp"

/* Funções lógicas */
void initializeCreditsButtons(Button& button, CreditsAssets& assets){
    float height {Constants::YUnit * 12};
    float center {Constants::ScreenWidth / 2.0f};
    float posY {Constants::YUnit * 82};

    float width {widthFromHeight(assets.returnToMenuButton.normal, height)};
    button.bounds = {center - width / 2.0f, posY, width, height};
}

void processCredits(Game& game){
    Button& button {game.buttons.creditsButton};
    button.update();

    if (button.isClicked()){
        game.gameState = GameState::MainMenu;
    }
}

/* Funções gráficas */
void initializeCreditsAssets(CreditsAssets& assets){
    std::string path {"../assets/credits_assets/sprites/"};

    assets.backgroundText = LoadTexture((path + "Background_text.png").c_str());
    assets.returnToMenuButton.normal = LoadTexture((path + "Return_to_menu.png").c_str());
    assets.returnToMenuButton.hovered = LoadTexture((path + "Hovered_return_to_menu.png").c_str());
    assets.returnToMenuButton.pressed = LoadTexture((path + "Pressed_return_to_menu.png").c_str());
}

void drawCredits(const Game& game){
    const GeneralAssets& gAssets {game.assets.generalAssets};
    const CreditsAssets& assets {game.assets.creditsAssets};

    drawTexture(gAssets.menuBackground, {0.0f, 0.0f, Constants::ScreenWidth, Constants::ScreenHeight});

    float textPosX {Constants::XUnit * 2};
    float textPosY {Constants::YUnit};
    float height {Constants::YUnit * 75};
    float width {widthFromHeight(assets.backgroundText, height)};
    Rectangle textDest {textPosX, textPosX, width, height};
    drawTexture(assets.backgroundText, textDest);

    Texture2D buttonTex {getButtonTex(game.buttons.creditsButton, assets.returnToMenuButton)};
    drawTexture(buttonTex, game.buttons.creditsButton.bounds);
}

void unloadCreditsAssets(CreditsAssets& assets){
    UnloadTexture(assets.backgroundText);
    UnloadTexture(assets.returnToMenuButton.normal);
    UnloadTexture(assets.returnToMenuButton.hovered);
    UnloadTexture(assets.returnToMenuButton.pressed);
}