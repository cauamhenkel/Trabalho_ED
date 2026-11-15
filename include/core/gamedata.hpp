#ifndef GAMEDATA_HPP
#define GAMEDATA_HPP

#include "assets.hpp"
#include "avl.hpp"
#include "buttons.hpp"
#include "common.hpp"
#include "dynamic_array.hpp"
#include "double_linked_list.hpp"
#include "hash.hpp"
#include "heap.hpp"
#include "queue.hpp"
#include "clients_and_assorted.hpp"
#include "burgers_and_assorted.hpp"

/* Structs que compõem o jogo */
struct GameData{
    GameplayState currentScreen {};
    Orders orders {};
    Queue clients {};
    Client currentClients[Constants::ClientsBeingServed] {};
    IngredientsHashMap checkers[Plates::Count] {};
    HashMap cache {};

    // inventarios
    // Geral
    Ingredient ingredientOnHand {};
    HandTool tool {HandTool::Hand};

    // Tela principal
    bool bottleOnPlace[Bottles::Count] {};
    Hamburger burgers[Plates::Count] {};
    int counterTops[CounterTops::Count] {};
    MinHeap perishablePiles[Perishables::Count] {};

    // Tela da esquerda
    Ingredient griddle[Constants::GriddleSlots] {};
    bool spatulaHolderOnPlace {true};

    // Tela da direita
    // Sim essa decisão é questionavel (pilha) mas é mais rapido assim, desculpe engenharia de software
    Ingredient cuttingBoard {};
    Hamburger cutPile {}; // pilha de ingredientes. Vou reutilizar tudo que uso no hamburguer porque é conveniente
    bool knifeHolderOnPlace {true};

    Timer totalSecondsOfGamplay {}; // Segundos q uma sessão de Gameplay durour;
    Timer secondsInAFrame {}; // Timer para monitar o tempo q um frame do processGameplay() demorou;

    int stamina {};
    int points {};
    bool passTurn {false};
};

struct GameButtons{
    GameplayButtons gameplayButtons {};
    Button mainMenuButtons[MMButtons::Count] {};
    Button pausedMenuButtons[PMButtons::Count] {};
    Button historyButtons[HistoryButtons::Count] {};

    Button creditsButton {};
    Button howToPlayButton {};
    Button optionsButton {};
    Button performanceReportButton {};
};

struct PerformanceReportInfo{
    std::string name {};
    double timeAccumulator {0.0f};
    bool editingName {};
};

struct Assets{
    GeneralAssets generalAssets {};
    GameplayAssets gameplayAssets {};
    MainMenuAssets mainMenuAssets {};
    PausedMenuAssets pausedMenuAssets {};
    HowToPlayAssets howToPlayAssets {};
    HistoryAssets historyAssets {};
    OptionsAssets optionsAssets {};
    CreditsAssets creditsAssets {};
    PerformanceReportAssets performanceReportsAssets {};
};

// struct que contem todos os dados. Precisa ter todos os .hpp como include para funcionar
struct Game{
    GameData gameData {};     // Informações da gameplay
    GameState gameState {};   // Parte atual do jogo sendo processada
    GameButtons buttons {};   // Botões do jogo
    PerformanceReportInfo performanceReportInfo {};
    History history {};       // Histórico das partidas
    Assets assets {};         // Assets do jogo
    bool exitGame {false};    // Variável para sair do jogo

    std::ofstream logFile {};     // arquivo para escrever os logs
    std::ofstream historyFile {}; // arquivo para escrever as novas pontuações
};

// Ponto único para trocar de gameState (definida em game.cpp).
// Limpa hovered/pressed dos botões dos menus para que a tela que entra não apareça com o visual da última vez que foi aberta.
// Ia ser util pra transições animadas, mas não deu pra fazer :(
void changeGameState(Game& game, GameState newState);

#endif