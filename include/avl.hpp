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

    void insert(Order d);
    void remove(int cod);    

    NodeAvl* search(int code);

    void printInOrder();

    /* Funções auxiliares */
    NodeAvl* insertAux(Order d);
    NodeAvl* removeAux(int code);
    NodeAvl* minimum();
    NodeAvl* rotRight();
    NodeAvl* rotLeft();
    NodeAvl* rebalance();
    void updateHeight();

};

int avlHeight(const NodeAvl* nodo);

int avlFb(const NodeAvl* nodo);


#endif
