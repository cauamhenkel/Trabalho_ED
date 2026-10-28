#ifndef DOUBLE_LINKED_LIST_HPP
#define DOUBLE_LINKED_LIST_HPP

#include "common.hpp"

struct NodeDList{
    Ingredient data {};
    NodeDList* prev {nullptr};
    NodeDList* next {nullptr};
};

struct Hamburger{
    NodeDList* top {nullptr};
    NodeDList* bottom {nullptr};
    int size {0};
    
    void addIngredient(const Ingredient& ing);
    bool removeIngredient(Ingredient& out);
    bool matchesOrder(const Order& order);

    void destroy();
};

#endif