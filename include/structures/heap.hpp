#ifndef HEAP_HPP
#define HEAP_HPP

#include "common.hpp"

struct MinHeap{
    Ingredient* arr {nullptr}; //TODO: criar struct de ingredientes perecíveis.
    int capacity {0};
    int size {0};

    void insert(Ingredient data);
    bool extractMin(Ingredient& dado);

    void initialize(int c);
    void destroy();

    //funções auxiliares
    void heapify(int i);
    void bubbleUp(int i);

    int parent(int i);
    int leftSon(int i);
    int rightSon(int i);

};



#endif