#ifndef STACK_HPP
#define STACK_HPP

#include "common.hpp"

struct Ingredient{
    char c;
};

struct NodeStack{
    Ingredient ingred;
    NodeStack* next;
};

struct Stack{
    NodeStack* top;

    void init();

    bool isEmpty();

    void reverse();

    Ingredient pop();
    void push(Ingredient ing);

    void destroy();

    int size();
};

#endif