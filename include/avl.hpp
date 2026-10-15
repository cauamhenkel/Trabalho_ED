#ifndef AVL_HPP
#define AVL_HPP

#include "common.hpp"

struct NodeAvl{
    Order data {};
    int height {};
    NodeAvl* left {nullptr};
    NodeAvl* right {nullptr};

    /* Funções da struct */
    NodeAvl* insert(Order& data);
    NodeAvl* search(int code);
    NodeAvl* remove(int code);    
    void destroy();
    void printInOrder();

    /* Funções auxiliares */
    void updateHeight();
    NodeAvl* minimum();
    NodeAvl* rotRight();
    NodeAvl* rotLeft();
    NodeAvl* rebalance();

};

struct Orders{
    NodeAvl* data {nullptr};
    int maxValue {};
    int minValue {};

    Order search(int code);
    void insert(Order& data);
    void remove(int code);    
    void destroy();
    void printInOrder();
};

/* Funções auxiliares soltas */
NodeAvl* initialize(Order& data);
int avlHeight(const NodeAvl* nodo);
int avlFb(const NodeAvl* nodo);

#endif
