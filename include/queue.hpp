#ifndef QUEUE_HPP
#define QUEUE_HPP

#include "common.hpp"

struct Client{
    int patience;
    Order order;
    bool valid;
};

struct NodeQueue{
    Client cli;
    NodeQueue* next;
};

struct Queue{
    NodeQueue* first; //FIFO
    NodeQueue* last; //LILO

    void init();

    void enqueue(Client c);
    Client dequeue();

    bool isEmpty();

    void destroy();

    int size();
};

#endif