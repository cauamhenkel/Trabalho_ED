#ifndef STATIC_ARRAY_HPP
#define STATIC_ARRAY_HPP

#include "common.hpp"

struct CurrentClients{
    Client* data {nullptr};
    int size {0};
    int capacity {0};

    void init(int cap);

    void insertEnd(const Client& entry);
    void overwrite(const Client& entry, int index);
    void remove(int index);

    Client* get(int index);

    void clear();
    void destroy();

};

#endif
