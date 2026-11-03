#ifndef DYNAMIC_ARRAY_HPP
#define DYNAMIC_ARRAY_HPP

#include "common.hpp"

struct History{
    HistoryEntry* data {nullptr};
    int size {0};
    int capacity {0};
    int start {0}; // inicio de onde vai ser lido na tela

    void insertEnd(const HistoryEntry& entry);
    void removeEnd();

    HistoryEntry* get(int index);
    void sort(bool alphabetic);

    void clear();
    void destroy();

    // Aumenta a capacidade do vetor, função auxiliar
    void increaseSize();
    void resize(int newSize);
};

#endif
