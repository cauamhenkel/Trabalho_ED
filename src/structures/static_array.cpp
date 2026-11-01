#include "static_array.hpp"

void CurrentClients::init(int cap){
    capacity = cap;
    data = new Client[capacity];
    size = 0;
}

void CurrentClients::overwrite(const Client& entry, int index){
    if(index>=capacity || index<0 || index>size){
        return;
    }
    if(index==size){
        ++size;
    }

    data[index]=entry;
}

void CurrentClients::insertEnd(const Client& entry){
    if (capacity == size){
        return;
    }
    // size aponta pro primeiro indice vazio
    data[size] = entry;
    ++size;
}

void CurrentClients::remove(int index){
    if (size > 0 && index>=0 && index<size){
        
        for(int i=index+1; i<size; i++){
            data[i-1]=data[i];
        }
        --size;
    }
}

Client* CurrentClients::get(int index){
    if (index < 0 || index >= size){
        return nullptr;
    }
    return &data[index];
}

void CurrentClients::clear(){
    size = 0;
}

void CurrentClients::destroy(){
    delete[] data;
    data = nullptr;
    size = 0;
    capacity = 0;
}
