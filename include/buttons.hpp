#ifndef BUTTONS_HPP
#define BUTTONS_HPP

#include "common.hpp"

struct Button{
    Rectangle bounds {};
    std::string text {};
    bool hovered {false};

    void update();
    bool isClicked() const;
};

#endif