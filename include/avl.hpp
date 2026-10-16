#ifndef AVL_HPP
#define AVL_HPP

#include "common.hpp"

struct NodeAvl{
    Order data {};
    int height {};
    NodeAvl* left {nullptr};
    NodeAvl* right {nullptr};
};

struct Orders{
    NodeAvl* data {nullptr};
    int maxValue {};
    int minValue {};

    Order search(int code);
    void insert(Order& newData);
    void remove(int code);    
    void destroy();
    void printInOrder();
};

/* Funções do NodeAvl */
NodeAvl* insertAvl(NodeAvl* node, Order& data);
NodeAvl* searchAvl(NodeAvl* node, int code);
NodeAvl* removeAvl(NodeAvl* node, int code);    
NodeAvl* destroyAvl(NodeAvl* node);
void printInOrderAvl(NodeAvl* node);

/* Funções auxiliares do nodeAvl */
int avlHeight(const NodeAvl* node);
int avlFb(const NodeAvl* node);
void updateHeightAvl(NodeAvl* node);
NodeAvl* rotRightAvl(NodeAvl* node);
NodeAvl* rotLeftAvl(NodeAvl* node);
NodeAvl* rebalanceAvl(NodeAvl* node);
NodeAvl* minimumAvl(NodeAvl* node);

#endif
