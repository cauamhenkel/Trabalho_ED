#include "buttons.hpp"

void Button::update(bool interactive){
    // só interage se não for transição
    hovered = interactive && CheckCollisionPointRec(GetMousePosition(), bounds);
    static constexpr float maxTimePressed {0.1f};

    if (GetTime() - lastTimeClicked > maxTimePressed){
        pressed = false;
    }
}

bool Button::isClicked(bool testRightClick) {
    if (hovered){
        if (!testRightClick && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || testRightClick && IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)){
            pressed = true;
            lastTimeClicked = GetTime();
            return true;
        }
    }
    return false;
}

void Button::reset(){
    hovered = false;
    pressed = false;
}

void updateButtons(Button* buttons, int count, bool interactive){
    for (int i {0}; i < count; ++i){
        buttons[i].update(interactive);
    }
}

void resetButtons(Button* buttons, int count){
    for (int i {0}; i < count; ++i){
        buttons[i].reset();
    }
}