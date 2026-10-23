#include "heap.hpp"

int MinHeap::parent(int i){
    return (i-1)/2;
}

int MinHeap::leftSon(int i){
    return 2*i + 1;
}

int MinHeap::rightSon(int i){
    return 2*i + 2;
}

void MinHeap::initialize(int c){
    capacity=c;
    arr = new Perishable[capacity];
    size=0;
}

void MinHeap::heapify(int i){
    
    int smallest=i;

    if(leftSon(i)<size && arr[leftSon(i)].turnsLeft<arr[smallest].turnsLeft)
        smallest=leftSon(i);
    if(rightSon(i)<size && arr[rightSon(i)].turnsLeft<arr[smallest].turnsLeft)
        smallest=rightSon(i);

    if(smallest!=i){
        std::swap(arr[i], arr[smallest]);
        heapify(smallest);
    }
}

void MinHeap::bubbleUp(int i) {
    if (i == 0) return; 

    if (arr[i].turnsLeft < arr[parent(i)].turnsLeft) {
        std::swap(arr[i], arr[parent(i)]);
        bubbleUp(parent(i));
    }
}

void MinHeap::insert(Perishable data){
    if(size>=capacity){
        return;
    }

    arr[size]=data;

    bubbleUp(size);

    size++;

}

bool MinHeap::extractMin(Perishable& dado){
    if(size<=0){
        return false;
    }
    Perishable last=arr[size-1];
    dado=arr[0];
    arr[0]=last;
    size--;
    heapify(0);
    return true;

}
void MinHeap::destroy(){
    capacity=0;
    size=0;
    delete[] arr;
    arr=nullptr;
}