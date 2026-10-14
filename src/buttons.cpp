#include "buttons.hpp"

void Button::update(){
    hovered = CheckCollisionPointRec(GetMousePosition(), bounds);
}

bool Button::isClicked() const{
    if (hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        return true;
    }
    return false;
}