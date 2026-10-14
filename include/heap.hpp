#ifndef HEAP_HPP
#define HEAP_HPP

struct Perishable{
    int turnsLeft;
};
#include "common.hpp"

struct MinHeap{
    Perishable* arr; //TODO: criar struct de ingredientes perecíveis.
    int capacity;
    int size;

    void insert(Perishable data);
    bool extractMin(Perishable& dado);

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