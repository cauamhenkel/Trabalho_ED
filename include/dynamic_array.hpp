#include "common.hpp"

struct DynamicArray{
    HistoryEntry* data {nullptr};
    int size {0};
    int capacity {0};

    void insertEnd(const HistoryEntry& entry);
    void removeEnd();

    HistoryEntry* get(int index);
    void sort();

    void clear();
    void destroy();

    // Aumenta a capacidade do vetor, função auxiliar
    void resize();
};