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
    int numRotations {0};
    int numNodes {0};
    int comparisons {0};
    int searches {0};
    double time{0};

    Order search(int code);
    void insert(const Order& newData);
    void remove(int code);    
    void destroy();
    void printInOrder();
};

/* Funções do NodeAvl */
NodeAvl* insertAvl(NodeAvl* node, const Order& data, int& numRots, int& numNodes);
NodeAvl* searchAvl(NodeAvl* node, int code, int& comps);
NodeAvl* removeAvl(NodeAvl* node, int code, int& numRots);    
NodeAvl* destroyAvl(NodeAvl* node);
void printInOrderAvl(NodeAvl* node);

/* Funções auxiliares do nodeAvl */
int avlHeight(const NodeAvl* node);
int avlFb(const NodeAvl* node);
void updateHeightAvl(NodeAvl* node);
NodeAvl* rotRightAvl(NodeAvl* node);
NodeAvl* rotLeftAvl(NodeAvl* node);
NodeAvl* rebalanceAvl(NodeAvl* node, int& numRots);
NodeAvl* minimumAvl(NodeAvl* node);

#endif
