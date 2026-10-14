#ifndef BUTTONS_HPP
#define BUTTONS_HPP

#include "common.hpp"

struct Button{
    Rectangle bounds {};
    bool hovered {false};
    Texture2D image {};

    void update();            
    bool isClicked() const;
};

#endif