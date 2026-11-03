#include "dynamic_array.hpp"

void History::insertEnd(const HistoryEntry& entry){
    if (capacity == size){
        increaseSize();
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
    resize(0);
}

void merge(bool alphabetic, int start, int mid, int end, HistoryEntry* aux, HistoryEntry* arr){
    int i, j, k;
    
    for(i=start; i<end; i++){
        aux[i]=arr[i];
    }

    i=start;
    j=mid;
    k=start;
    while(i<mid && j<end){
        if(!alphabetic){
            if(aux[i].points>=aux[j].points){
                arr[k]=aux[i];
                i++;
            }
            else{
                arr[k]=aux[j];
                j++;
            }
        }
        else{
            if(aux[i].name<=aux[j].name){
                arr[k]=aux[i];
                i++;
            }
            else{
                arr[k]=aux[j];
                j++;
            }
        }
        k++;
    }
    while(i<mid){
        arr[k]=aux[i];
        i++;
        k++;
    }
    while(j<end){
        arr[k]=aux[j];
        j++;
        k++;
    }
}

void mergeSort(bool alphabetic, int start, int end, HistoryEntry* arr, HistoryEntry* aux){
    if(end - start > 1){
        int mid = start + (end-start)/2;

        mergeSort(alphabetic, start, mid, arr, aux);
        mergeSort(alphabetic, mid, end, arr, aux);

        merge(alphabetic, start, mid, end, aux, arr);
    }
}

void History::sort(bool alphabetic){
    HistoryEntry* aux=new HistoryEntry[size];
    mergeSort(alphabetic, 0, size, data, aux);
    delete[] aux;
}

void History::destroy(){
    delete[] data;
    data = nullptr;
    size = 0;
    capacity = 0;
}

void History::increaseSize(){
    HistoryEntry* temp {};
    // arbitrário, só pra n dar merda no inicio
    if (capacity < 5){
        temp = new HistoryEntry[capacity + 2];
        capacity += 2;
    }
    else{
        temp = new HistoryEntry[(int)(capacity*1.5)];
        capacity = (int)(capacity*1.5);
    }

    // copia os valores
    for (int i {0} ; i < size ; ++i){
        temp[i] = data[i];
    }

    delete[] data;
    data = temp;
}

void History::resize(int newSize){
    if (newSize == size){
        return;
    }
    
    if (newSize <= 0){
        delete[] data;
        data = nullptr;
        size = 0;
        capacity = 0;
        return;
    }

    HistoryEntry* temp {new HistoryEntry[newSize]};
    int min {std::min(size, newSize)};
    
    for (int i {0} ; i < min ; ++i){
        temp[i] = data[i];
    }
    delete[] data;
    
    data = temp;
    size = newSize;
    capacity = newSize;
}