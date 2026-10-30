#include "double_linked_list.hpp"

void Hamburger::addIngredient(const Ingredient& ing){
    NodeDList* newNode {new NodeDList};
    newNode->data = ing;
    newNode->next = top;
    newNode->prev = nullptr;
    
    if (top == nullptr){
        top = newNode;
        bottom = newNode;
    }
    else{
        top->prev = newNode;
        top = newNode;
    }
    ++size;
}

bool Hamburger::removeIngredient(Ingredient& out){
    if (top == nullptr){
        return false;
    }
    out = top->data;

    NodeDList* deleteNode {top};
    top = top->next;
    
    if (top == nullptr){
        bottom = nullptr;
    }
    else{
        top->prev = nullptr;
    }
    delete deleteNode;
    --size;
    return true;
}

void Hamburger::destroy(){
    if (top == nullptr){
        return;
    }
    
    NodeDList* prev {};
    NodeDList* current {top};
    
    while (current->next != nullptr){
        prev = current;
        current = current->next;
        delete prev;
    }
    delete current;
    top = nullptr;
    bottom = nullptr;
    size = 0;
}

bool Hamburger::matchesOrder(const Order& order){
    if ((std::size_t)size != order.order.size()){
        return false;
    }
    NodeDList* current {bottom};
    
    // A string é lida de baixo pra cima, então se lê a stack de baixo pra cima também
    for (char ing : order.order){
        if (current->data.ingredient != ing){
            return false;
        }
        // anda de trás pra frente
        current = current->prev;
    }
    return true;
}