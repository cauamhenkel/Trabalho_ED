#ifndef BUTTONS_HPP
#define BUTTONS_HPP

#include "common.hpp"

struct Button{
    Rectangle bounds {};
    bool hovered {false};
    bool pressed {false};
    double lastTimeClicked {};

    void update(bool interactive = true);
    bool isClicked(bool testRightClick = false);

    // Limpa hovered/pressed sem mexer nos bounds
    void reset();
};

/* Structs para botões */
namespace MMButtons{
    enum Id{
        NewGame,
        Options,
        HowToPlay,
        History,
        Credits,
        Exit,
        Count
    };
    enum Tex{
        NewGameTex,
        OptionsTex,
        HowToPlayTex,
        HistoryTex,
        CreditsTex,
        ExitTex,
        CountTex
    };
}

namespace PMButtons{
    enum Id{
        ReturnToGame,
        ReturnToMenu,
        Exit,
        Count
    };
    enum Tex{
        ReturnToGameTex,
        ReturnToMenuTex,
        ExitTex,
        CountTex
    };
}

namespace HistoryButtons{
    enum Id{
        FirstPage,
        PrevPage,
        BackToMenu,
        NextPage,
        LastPage,
        Count
    };
    enum Tex{
        NextPageTex,
        LastPagetex,
        BackToMenuTex,
        CountTex
    };
}

struct GameplayButtons{
    // Botoes da tela principal
    Button breads[Breads::Count] {};
    Button bottles[Bottles::Count] {};
    Button counterTops[CounterTops::Count] {};
    Button deliverBells[Constants::ClientsBeingServed] {};
    Button perishables[Perishables::Count] {};
    Button plates[Plates::Count] {};
    Button trash {};

    // Botoes da tela da esquerda
    Button griddle[Constants::GriddleSlots] {};
    Button fridge[Perishables::Count] {};
    Button spatulaHolder {};

    // Botoes da tela direita
    Button cuttingBoard[CuttingBoard::Count] {};
    Button knifeHolder {};
    Button bigCounterTops[BigCounterTops::Count] {};
};

/* Funções auxiliares */
void updateButtons(Button* buttons, int count, bool interactive = true);
void resetButtons(Button* buttons, int count);

#endif
