#ifndef QUEUE_HPP
#define QUEUE_HPP

#include "common.hpp"

struct NodeQueue{
    Client cli {};
    NodeQueue* next {nullptr};
};

struct Queue{
    NodeQueue* first {nullptr}; //FIFO
    NodeQueue* last {nullptr}; //LILO

    void init();

    void enqueue(Client c);
    Client dequeue();

    bool isEmpty();

    void destroy();

    int size();
};

#endif