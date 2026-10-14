#include "hash.hpp"

void HashMap::init(size_t s, std::function<size_t(int, size_t)> hashFu){
    size=s;
    hashFunc=hashFu;
    buckets=new NodeHash*[s];
    for(size_t i=0; i<s; i++){
        buckets[i]=nullptr;
    }
}

bool HashMap::contains(int key){
    size_t i=hashFunc(key, size);
    for(NodeHash* current=buckets[i]; current!=nullptr; current=current->next){
        if(current->data.code==key) return true;
    }
    return false;
}

bool HashMap::insert(int key, std::string value){
    size_t i = hashFunc(key, size);
    for(NodeHash* current = buckets[i]; current != nullptr; current = current->next){
        if(current->data.code == key){
            current->data.order = value;
            return false;
        }
    }
    NodeHash* novo=new NodeHash;
    novo->data.code=key;
    novo->data.order=value;
    novo->next=buckets[i];
    buckets[i]=novo;
    return true;
}

void HashMap::destroy(){
    for(size_t i=0; i<size; i++){
        for(NodeHash* current=buckets[i]; current!=nullptr; ){
            NodeHash* toDelete=current;
            current=current->next;
            delete toDelete;
        }
    }
    delete[] buckets;
    buckets=nullptr;
    size=0;
}

bool HashMap::get(int key, std::string& out) {
    size_t i = hashFunc(key, size);
    for (NodeHash* current = buckets[i]; current!=nullptr; current = current->next) {
        if (current->data.code == key) {
            out = current->data.order;
            return true;
        }
    }
    return false;
}

bool HashMap::remove(int key){
    size_t i = hashFunc(key, size);
    NodeHash* prev=nullptr;
    if (buckets[i]==nullptr){
        return false;
    }
    if(buckets[i]->order.code==key){
        NodeHash* n = buckets[i]->next;
        delete buckets[i];
        buckets[i]=n;
        return true;
    }
    for(NodeHash* current = buckets[i]; current!=nullptr; prev=current, current=current->next){
        if(current->order.code==key){
            prev->next=current->next;
            delete current;
            return true;
        }
    }
    return false;
}
