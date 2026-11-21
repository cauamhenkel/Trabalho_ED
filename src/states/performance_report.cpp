#include "performance_report.hpp"

/* Funções lógicas */
void initializePerformanceReportButtons(Button& button, PerformanceReportAssets& assets){
    float center {Constants::ScreenWidth / 2.0f};
    float width {Constants::XUnit * 30};
    float height {heightFromWidth(assets.nameEntryButton, width)};
    float posX {center - width / 2.0f};
    float posY {Constants::YUnit * 40};

    button.bounds = {posX, posY, width, height};
}

void processPerformanceReport(Game& game){
    Button& button {game.buttons.performanceReportButton};
    button.update();

    PerformanceReportInfo& info {game.performanceReportInfo};

    // Esse acumulador é resetado toda vez q se muda de clique pra garantir que fique padronizado as trocas
    info.timeAccumulator += GetFrameTime();

    if (button.isClicked()){
        info.editingName = true;
        info.timeAccumulator = 0.0f;
    }
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !button.isClicked()){
        info.editingName = false;
        info.timeAccumulator = 0.0f;
    }
    if (info.editingName){
        // Captura caracteres imprimíveis (incluindo letras, números e símbolos como *, -, \, etc.)
        int key {GetCharPressed()};
        while (key > 0) {
            if (key >= 32 && key <= 126 && info.name.length() < Constants::maxNameLenght) {
                info.name += static_cast<char>(key);
            }
            key = GetCharPressed();
        }

        // Apaga o último caractere se Backspace for pressionado
        if (IsKeyPressed(KEY_BACKSPACE) && !info.name.empty()) {
            info.name.pop_back();
        }
    }
    if (IsKeyPressed(KEY_ENTER) && info.name.length() > 0){
        game.history.insertEnd({info.name, game.gameData.points});
        game.gameState = GameState::MainMenu;
        game.historyFile << info.name << "\n" << game.gameData.points << "\n";
    }
}

/* Funções gráficas */
void initializePerformanceReportAssets(PerformanceReportAssets& assets){
    std::string path {"assets/performance_report_assets/sprites/"};

    assets.nameEntryButton = LoadTexture((path + "Name_entry.png").c_str());
}

void drawPerformanceReport(const Game& game){
    const Button& button {game.buttons.performanceReportButton};
    const GeneralAssets& gAssets {game.assets.generalAssets};
    const PerformanceReportAssets& assets {game.assets.performanceReportsAssets};
    const PerformanceReportInfo& info {game.performanceReportInfo};

    drawTexture(gAssets.menuBackground, {0.0f, 0.0f, Constants::ScreenWidth, Constants::ScreenWidth});

    drawTexture(assets.nameEntryButton, button.bounds);

    const Font& font {gAssets.font};
    float xMarginText {Constants::XUnit * 1.5f};
    float fontSize {Constants::XUnit * 3};
    float spacing {2};
    float posXText {button.bounds.x + xMarginText};
    float posYText {button.bounds.y + button.bounds.height /2.0f - fontSize / 2.0f};
    float dotsChangePeriod {0.8f};
    float verticalBarChangePeriod {0.5f};
    Color color {137, 66, 9, 255};

    float center {Constants::ScreenWidth / 2.0f};
    float posYTitle {Constants::YUnit * 20};
    float titleFontSize {Constants::XUnit * 6};

    DrawTextEx(font, "Fim de jogo", {center - MeasureTextEx(font, "Fim de jogo", titleFontSize, spacing).x / 2.0f, posYTitle}, titleFontSize, spacing, color);

    if (!info.editingName && info.name.length() <= 0){
        int phase {(int)(info.timeAccumulator / dotsChangePeriod) % 3};
        
        static std::string buffer = "Insira seu nome.";
        static int lastPhase = -1;

        // Reconstrói a string apenas quando a fase dos pontos mudar
        if (phase != lastPhase) {
            if (phase == 0) {
                buffer = "Insira seu nome.";
            } else if (phase == 1) {
                buffer = "Insira seu nome..";
            } else {
                buffer = "Insira seu nome...";
            }
            lastPhase = phase;
        }
        
        DrawTextEx(font, buffer.c_str(), {posXText, posYText}, fontSize, spacing, color);
    }
    // se está sendo editado
    else if (!info.editingName){
        DrawTextEx(font, info.name.c_str(), {posXText, posYText}, fontSize, spacing, color);
    }
    else{
        DrawTextEx(font, info.name.c_str(), {posXText, posYText}, fontSize, spacing, color);
        float posXVerticalBar {posXText + MeasureTextEx(font, info.name.c_str(), fontSize, spacing).x};
        int phase {(int)(info.timeAccumulator / verticalBarChangePeriod) % 2};
        if (phase == 0){
            DrawTextEx(font, "|", {posXVerticalBar, posYText}, fontSize, spacing, color);
        }
    }
}

void unloadPerformanceReportAssets(PerformanceReportAssets& assets){
    UnloadTexture(assets.backgroundText);
    UnloadTexture(assets.nameEntryButton);
}