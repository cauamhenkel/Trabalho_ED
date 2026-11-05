#include "history.hpp"

/* Funções lógicas */
void initializeHystoryButtons(Button buttons[], HistoryAssets& assets){
    float height {Constants::YUnit * 15};
    float center {Constants::ScreenWidth / 2.0f};
    float posY {Constants::YUnit * 80};
    float buttonDist {Constants::XUnit * 5};

    float btmWidth {widthFromHeight(assets.buttons[HistoryButtons::BackToMenuTex].normal, height)};
    buttons[HistoryButtons::BackToMenu] = {center - btmWidth / 2.0f, posY, btmWidth, height};

    float width {widthFromHeight(assets.buttons[HistoryButtons::NextPageTex].normal, height)};
    
    float ppPosX = center - btmWidth / 2.0f - buttonDist - width;
    buttons[HistoryButtons::PrevPage].bounds = {ppPosX, posY, width, height};

    float fpPosX = ppPosX - buttonDist - width;
    buttons[HistoryButtons::FirstPage].bounds = {fpPosX, posY, width, height};

    float npPosX = center + btmWidth / 2.0f + buttonDist;
    buttons[HistoryButtons::NextPage].bounds = {npPosX, posY, width, height};

    float lpPosX = npPosX + buttonDist + width;
    buttons[HistoryButtons::LastPage].bounds = {lpPosX, posY, width, height};
}

void processHistory(Game& game){
    Button* buttons {game.buttons.historyButtons};
    updateButtons(buttons, HistoryButtons::Count);

    int entriesPerPage {20};
    int maxStart {std::max(0, game.history.size - entriesPerPage)};
    History& hist {game.history};
    
    if (buttons[HistoryButtons::BackToMenu].isClicked()){
        changeGameState(game, GameState::MainMenu);
    }
    if (buttons[HistoryButtons::FirstPage].isClicked()){
        hist.start = 0;
    }
    if (buttons[HistoryButtons::PrevPage].isClicked()){
        hist.start -= entriesPerPage;
        if (hist.start < 0){
            hist.start = 0;
        }
    }
    if (buttons[HistoryButtons::NextPage].isClicked()){
        hist.start += entriesPerPage;
        if (hist.start > maxStart){
            hist.start = maxStart;
        }
    }
    if (buttons[HistoryButtons::LastPage].isClicked()){
        hist.start = maxStart;
    }
}

/* Funções gráficas */
void initializeHistoryAssets(HistoryAssets& assets){
    std::string path {"../assets/history_assets/sprites/"};

    assets.namesBackground = LoadTexture((path + "Names_background.png").c_str());

    assets.buttons[HistoryButtons::NextPageTex].normal = LoadTexture((path + "Next_page.png").c_str());
    assets.buttons[HistoryButtons::NextPageTex].hovered = LoadTexture((path + "Hovered_next_page.png").c_str());
    assets.buttons[HistoryButtons::NextPageTex].pressed = LoadTexture((path + "Pressed_next_page.png").c_str());
    assets.buttons[HistoryButtons::LastPagetex].normal = LoadTexture((path + "Last_page.png").c_str());
    assets.buttons[HistoryButtons::LastPagetex].hovered = LoadTexture((path + "Hovered_last_page.png").c_str());
    assets.buttons[HistoryButtons::LastPagetex].pressed = LoadTexture((path + "Pressed_last_page.png").c_str());
    assets.buttons[HistoryButtons::BackToMenuTex].normal = LoadTexture((path + "Back_to_menu.png").c_str());
    assets.buttons[HistoryButtons::BackToMenuTex].hovered = LoadTexture((path + "Hovered_back_to_menu.png").c_str());
    assets.buttons[HistoryButtons::BackToMenuTex].pressed = LoadTexture((path + "Pressed_return_to_menu.png").c_str());
}

void drawHistory(const Game& game){
    const Button* buttons {game.buttons.historyButtons};
    const HistoryAssets& assets {game.assets.historyAssets};
    const GeneralAssets& genAssets {game.assets.generalAssets};
    const Font& font {genAssets.font};

    drawTexture(genAssets.menuBackground, {0, 0, Constants::ScreenWidth, Constants::ScreenHeight});

    // Faz o fundo para os nomes
    float initPosX {buttons[HistoryButtons::FirstPage].bounds.x};
    float initPosY {Constants::YUnit * 5};
    float width {buttons[HistoryButtons::LastPage].bounds.x + buttons[HistoryButtons::LastPage].bounds.width - initPosX};
    float height {heightFromWidth(assets.namesBackground, width)};

    drawTexture(assets.namesBackground, {initPosX, initPosY, width, height});

    // Escreve os nomes e pontos
    float fontSize {Constants::XUnit * 3};
    float spacing {2};
    Color color {137, 66, 9, 255};

    int numColumns {4};
    int numRows {5};
    float outMargin {width * 0.015f};
    float innerMargin {width * 0.008f};

    float recWidth {(width - 2 * outMargin - (numColumns - 1) * innerMargin) / numColumns};
    float recHeight {(height - 2 * outMargin - (numRows - 1) * innerMargin) / numRows};

    float xMargin {Constants::XUnit * 0.5f};
    float yMargin {Constants::YUnit * 0.5f};

    const History& hist {game.history};

    for (int row {0} ; row < numRows ; ++row){
        for (int col {0} ; col < numColumns ; ++col){
            int index {hist.start + row * numColumns + col};
            if (index >= hist.size){
                break; // sem entrada, não desenha nada
            }

            const HistoryEntry& entry {hist.data[index]};

            Vector2 cell {
                initPosX + outMargin + col * (recWidth + innerMargin),
                initPosY + outMargin + row * (recHeight + innerMargin)
            };
            Vector2 pos {cell.x + xMargin, cell.y + yMargin};

            DrawTextEx(font, entry.name.c_str(), pos, fontSize, spacing, color);
            DrawTextEx(font, TextFormat("%d", entry.points), {pos.x, pos.y + fontSize + yMargin}, fontSize, spacing, color);
        }
    }

    const ButtonTextures* buttonTexs {game.assets.historyAssets.buttons};
    static constexpr int texOf[] {
        HistoryButtons::LastPagetex,
        HistoryButtons::NextPageTex,
        HistoryButtons::BackToMenuTex,
        HistoryButtons::NextPageTex,
        HistoryButtons::LastPagetex,

    };
    bool reverses[] {true, true, false, false, false};
    
    for (int i {0} ; i < HistoryButtons::Count ; ++i){
        Texture2D tex {getButtonTex(buttons[i], buttonTexs[texOf[i]])};
        drawTexture(tex, buttons[i].bounds, false, reverses[i]);
    }
}

void unloadHistoryAssets(HistoryAssets& assets){
    UnloadTexture(assets.namesBackground);

    for (int i {0} ; i < HistoryButtons::CountTex ; ++i){
        UnloadTexture(assets.buttons[i].normal);
        UnloadTexture(assets.buttons[i].hovered);
        UnloadTexture(assets.buttons[i].pressed);
    }
}

/* Funções auxiliares lógicas */
void sortHistory(History& hist, std::ofstream& logFile){
    Timer t {};
    double loadTime {};

    logFile << "-- Ordenacao do historico (ao acessar Historico) --\n";
    logFile << "Tamanho: " << hist.size << " entradas\n";

    // ordena alfabético
    timer_iniciar(&t);
    hist.sort(true);
    loadTime = timer_parar(&t);
    logFile << "Merge Sort (Por ordem alfabetica): " << loadTime << " s\n";
    
    // ordena por pontos
    timer_iniciar(&t);
    hist.sort(false);
    loadTime = timer_parar(&t);
    logFile << "Merge Sort (Por pontuacao): " << loadTime << " s\n";

    
}