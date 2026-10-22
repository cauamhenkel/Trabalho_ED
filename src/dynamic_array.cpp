#include "dynamic_array.hpp"

void DynamicArray::insertEnd(const HistoryEntry& entry){
    if (capacity == size){
        resize();
    }
    // size aponta pro primeiro indice vazio
    data[size] = entry;
    ++size;
}

void DynamicArray::removeEnd(){
    if (size > 0){
       --size; 
    }
}

HistoryEntry* DynamicArray::get(int index){
    if (index < 0 || index >= size){
        return nullptr;
    }
    return &data[index];
}

void DynamicArray::clear(){
    size = 0;
}

void DynamicArray::sort(){
    
}

void DynamicArray::destroy(){
    delete[] data;
    data = nullptr;
    size = 0;
    capacity = 0;
}

void DynamicArray::resize(){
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