#ifndef HASH_HPP
#define HASH_HPP

#include "common.hpp"

struct NodeHash{
    Order data;
    NodeHash* next;
};

struct HashMap{
    size_t size;
    int elements;
    int hits;
    int misses;
    int collisions;
    NodeHash** buckets;
    std::function<size_t(int, size_t)> hashFunc;

    void init(size_t s, std::function<size_t(int, size_t)> hashFu);
    void destroy();
    void clear();

    
    bool insert(int key, std::string value);
    bool remove(int key);

    bool contains(int key);
    bool get(int key, std::string& out);

    
};

#endif