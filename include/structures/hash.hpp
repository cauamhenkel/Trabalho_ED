#ifndef HASH_HPP
#define HASH_HPP

#include "common.hpp"

struct NodeHash{
    Order data {};
    NodeHash* next {nullptr};
};

size_t hash(int key, size_t size);

struct HashMap{
    size_t size {0};
    int elements {0};
    int hits {0};
    int misses {0};
    int collisions {0};
    NodeHash** buckets {nullptr};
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