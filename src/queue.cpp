#include "queue.hpp"

void Queue::init(){
    first=nullptr;
    last=nullptr;
}

bool Queue::isEmpty(){
    return first==nullptr && last==nullptr;
}

void Queue::enqueue(Client c){
    NodeQueue* novo=new NodeQueue;
    novo->cli=c;
    novo->next=nullptr;
    if(isEmpty()){
        first=novo;
    }else{
        last->next=novo;
    }
    last=novo;

}

Client Queue::dequeue(){
    Client retValue;
    if(!isEmpty()){
        retValue=first->cli;
        retValue.valid=true;
    }else{
        retValue.valid=false;
        return retValue;
    }

    if(first==last){
        last=nullptr;
    }

    NodeQueue* old=first;
    first=first->next;
    delete old;

    return retValue;
}

void Queue::destroy(){
    while(!isEmpty()){
        dequeue();
    }
}

int Queue::size(){
    Queue q;
    q.init();
    int counter=0;
    while(!isEmpty()){
        q.enqueue(dequeue());
        counter++;
    }
    first=q.first;
    last=q.last;
    return counter;
}