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
namespace GPButtons{
    enum Id{
        FirstPlate,
        SecondPlate,
        ThirdPlate,
        Count
    };
    enum Tex{
        PlateTex,
        CountTex
    };
}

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
