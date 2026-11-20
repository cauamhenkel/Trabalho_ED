#ifndef BURGERS_ASSORTED_HPP
#define BURGERS_ASSORTED_HPP

#include "common.hpp"
#include "stack.hpp"
#include "double_linked_list.hpp"


struct IndicesArray{
    int* data {nullptr};
    int size {0};
    int capacity {0};

    void insertEnd(int entry);
    void removeEnd();
    void remove(int index);



    void clear();
    void destroy();
    int search(int needle); // needle pq descobri recentemente q existe q existe uma convenção de 
    // chamar o q vc está procurando de needle e a coisa q vc está procurando em de haystack e achei fofinho.

    // Aumenta a capacidade do vetor, função auxiliar
    void increaseSize();
    void resize(int newSize);
};


Ingredient charToIngredient(char c);

size_t ingredientHash(Ingredient ing, size_t size);

struct IngredientsHashNode{
    Ingredient data;
    int amount {0};
    int targetAmount {0};
    IndicesArray indices;
    IngredientsHashNode* next;

};

struct IngredientsHashMap{
    size_t size {0};
    IngredientsHashNode** buckets {nullptr};

    void init(size_t s);
    void destroy();
    void clear();

    
    bool insert(Ingredient key, int index);


    bool check(Ingredient key, int index);

    int calcPoints();

    
};

void deliverBurger(Hamburger& burg, Client& client, int& points, IngredientsHashMap& checker);




#endif
