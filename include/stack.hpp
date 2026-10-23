#ifndef STACK_HPP
#define STACK_HPP

#include "common.hpp"

struct NodeStack{
    Ingredient ingred {};
    NodeStack* next {nullptr};
};

struct Stack{
    NodeStack* top {nullptr};

    void init();

    bool isEmpty();

    void reverse();

    Ingredient pop();
    void push(Ingredient ing);

    void destroy();

    int size();
};

#endif