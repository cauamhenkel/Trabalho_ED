#include "dynamic_array.hpp"

void History::insertEnd(const HistoryEntry& entry){
    if (capacity == size){
        resize();
    }
    // size aponta pro primeiro indice vazio
    data[size] = entry;
    ++size;
}

void History::removeEnd(){
    if (size > 0){
       --size; 
    }
}

HistoryEntry* History::get(int index){
    if (index < 0 || index >= size){
        return nullptr;
    }
    return &data[index];
}

void History::clear(){
    size = 0;
}

void History::sort(){
    
}

void History::destroy(){
    delete[] data;
    data = nullptr;
    size = 0;
    capacity = 0;
}

void History::resize(){
    HistoryEntry* temp {};
    // arbitrário, só pra n dar merda no inicio
    if (capacity < 5){
        temp = new HistoryEntry[static_cast<int>(capacity + 2)];
        capacity += 2;
    }
    else{
        temp = new HistoryEntry[static_cast<int>(capacity*1.5)];
        capacity = static_cast<int>(capacity*1.5);
    }

    // copia os valores
    for (int i {0} ; i < size ; ++i){
        temp[i] = data[i];
    }

    delete[] data;
    data = temp;
}