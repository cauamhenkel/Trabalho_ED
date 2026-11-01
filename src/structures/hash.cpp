#include "hash.hpp"

void HashMap::init(size_t s, std::function<size_t(int, size_t)> hashFu){
    size=s;
    hashFunc=hashFu;
    elements=0;
    buckets=new NodeHash*[s];
    for(size_t i=0; i<s; i++){
        buckets[i]=nullptr;
    }
}

bool HashMap::contains(int key){
    size_t i=hashFunc(key, size);
    for(NodeHash* current=buckets[i]; current!=nullptr; current=current->next){
        if(current->data.code==key){
            return true;  
        }
    }
    return false;
}

bool HashMap::insert(int key, std::string value){
    size_t i = hashFunc(key, size);
    if(buckets[i]!=nullptr){
        collisions++;
    }
    for(NodeHash* current = buckets[i]; current != nullptr; current = current->next){
        if(current->data.code == key){
            collisions--;
            return false;
        }
    }
    NodeHash* novo=new NodeHash;
    novo->data.code=key;
    novo->data.order=value;
    novo->next=buckets[i];
    buckets[i]=novo;
    elements++;
    return true;
}

void HashMap::clear(){
    for(size_t i=0; i<size; i++){
        for(NodeHash* current=buckets[i]; current!=nullptr; ){
            NodeHash* toDelete=current;
            current=current->next;
            delete toDelete;
        }
        buckets[i]=nullptr;
    }
    elements=0;
    hits=0;
    misses=0;
    collisions=0;
}

void HashMap::destroy(){
    clear();
    delete[] buckets;
    buckets=nullptr;
    size=0;
    elements=0;
}

bool HashMap::get(int key, std::string& out) {
    size_t i = hashFunc(key, size);
    for (NodeHash* current = buckets[i]; current!=nullptr; current = current->next) {
        if (current->data.code == key) {
            out = current->data.order;
            hits++;
            return true;
        }
    }
    misses++;
    return false;
}

bool HashMap::remove(int key){
    size_t i = hashFunc(key, size);
    NodeHash* prev=nullptr;
    if (buckets[i]==nullptr){
        return false;
    }
    if(buckets[i]->data.code==key){
        NodeHash* n = buckets[i]->next;
        delete buckets[i];
        buckets[i]=n;
        elements--;
        return true;
    }
    for(NodeHash* current = buckets[i]; current!=nullptr; prev=current, current=current->next){
        if(current->data.code==key){
            prev->next=current->next;
            delete current;
            elements--;
            return true;
        }
    }
    return false;
}

size_t hash(int key, size_t size){
    double product = key * Constants::Knuth;
    double frac=product-std::floor(product);
    return static_cast<size_t>(size*frac);
}