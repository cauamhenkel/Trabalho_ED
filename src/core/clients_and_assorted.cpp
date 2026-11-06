#include "clients_and_assorted.hpp"

void moveNextClientToCurrent(Queue& q, Client curr[], int index){
    curr[index]=q.dequeue();
}

void generateClientOrder(Client& c, Orders& avl, int code){
    c.order=avl.search(code);
}

std::mt19937 seedAvlGenerator(unsigned int seed){
    return std::mt19937(seed);
}

void generateQueueOfClients(Queue& q, std::mt19937& rng, std::uniform_int_distribution<int> patienceRange, std::uniform_int_distribution<int> clientAssetsRange, int quantity, Orders& avl, HashMap& map){
    std::uniform_int_distribution<int> treeRange(std::max(avl.minValue, Constants::ValMinOrders), std::min(avl.maxValue, Constants::ValMaxOrders));
    q.init();

    for(int i=0; i<quantity; i++){
        addRandomClientToQueue(q, rng, treeRange, patienceRange, clientAssetsRange, avl, map);
    }
}

void addRandomClientToQueue(Queue& q, std::mt19937& rng, std::uniform_int_distribution<int> treeRange, std::uniform_int_distribution<int> patienceRange, std::uniform_int_distribution<int> clientAssetsRange, Orders& avl, HashMap& map){
    Client c;
    c.valid=true;
    c.patience=patienceRange(rng);
    c.id=clientAssetsRange(rng);
    c.order.code=-1;
    bool hit {};
    while(c.order.code==-1){
        int random=treeRange(rng);
        hit=map.get(random, c.order.order);
        if(hit){
            c.order.code=random;
        }else{
            generateClientOrder(c, avl, random);
        }
    }
    if(!hit){
        map.insert(c.order.code, c.order.order);
    }
    q.enqueue(c);
}

void removeClientFromCurrentClients(Queue& q, Client curr[], int clientIndex){
    if(!q.isEmpty()){
        moveNextClientToCurrent(q, curr, clientIndex);
    }
    else{
        curr[clientIndex].valid=false;
    }
    
}