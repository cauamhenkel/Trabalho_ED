#ifndef BUTTONS_HPP
#define BUTTONS_HPP

#include "common.hpp"

struct Button{
    Rectangle bounds {};
    bool hovered {false};

    void update();
    bool isClicked() const;
};

/* Structs para botões */
namespace Plates{
    enum Id{
        Center,
        Left,
        Right,
        Count
    };
}

struct GameplayButtons{
    Button plates[Plates::Count] {};
    Button counterTops[CounterTops::Count] {};
};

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

/* Funções auxiliares */
void updateButtons(Button* buttons, int count);

#endif
