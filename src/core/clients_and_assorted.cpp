#include "clients_and_assorted.hpp"

void moveNextClientToCurrent(Queue& q, CurrentClients& curr){
    curr.insertEnd(q.dequeue());
}

void generateClientOrder(Client& c, const Orders& avl, int code){
    c.order=avl.search(code);
}

std::mt19937 seedAvlGenerator(unsigned int seed){
    return std::mt19937 gen(seed);
}

Queue generateQueueOfClients(std::mt19937 rng, std::uniform_int_distribution<int> patienceRange, int quantity, const Orders& avl){
    std::uniform_int_distribution<int> treeRange(avl.minValue, avl.maxValue);

    Queue q;
    q.init();

    for(int i=0; i<quantity; i++){
        addRandomClientToQueue(q, rng, treeRange, patienceRange, avl);
    }
}

void addRandomClientToQueue(Queue& q, std::mt19937 rng, std::uniform_int_distribution<int> treeRange, std::uniform_int_distribution<int> patienceRange, const Orders& avl){
    Client c;
    c.valid=true;
    c.patience=patienceRange(rng);
    c.order.code=-1;
    while(c.order.code=-1){
        generateClientOrder(c, avl, treeRange(rng));
    }
}

void removeClientFromCurrentClients(Queue& q, CurrentClients& curr, int clientIndex){
    curr.remove(clientIndex);
    if(!q.isEmpty()){
        moveNextClientToCurrent(q, curr);
    }
}