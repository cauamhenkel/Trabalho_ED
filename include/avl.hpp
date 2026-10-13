#ifndef AVL_HPP
#define AVL_HPP
#include "game.hpp"

struct NodeAvl {
    Order data {};
    int heigth {};

    NodoAvl *left {nullptr};
    NodoAvl *dir {nullptr};

    /* Funções da struct */
    void initialize(Order d);
    void destroy();

    NodeAvl* insert(int d);
    NodeAvl* remove(int code);

    NodeAvl* search(int code);

    void printInOrder();

    /* Funções auxiliares */
    NodeAvl* minimum();
    NodeAvl* rotRight();
    NodeAvl* rotLeft();
    NodeAvl* rebalance();
    void updateHeight();

};

int avlHeight(const NodeAvl* nodo);

int avlFb(const NodeAvl* nodo);


#endif
