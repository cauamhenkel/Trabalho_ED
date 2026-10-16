#include "stack.hpp"

void Stack::init(){
    top=nullptr;
}

void Stack::push(Ingredient ing){
    NodeStack* novo = new NodeStack;
    novo->ingred=ing;
    novo->next=top;
    top=novo;
}

bool Stack::isEmpty(){
    return top==nullptr;
}

void Stack::reverse(){
    Stack s;
    s.init();
    while(!isEmpty()){
        s.push(pop());
    }
    top=s.top;
}

Ingredient Stack::pop(){
    if(isEmpty()){
        Ingredient retValue;
        retValue.ingredient = '\0';
        retValue.remainingTurns = 0;
        retValue.state = IngredientState::Rotten;
        return retValue;
    }
    Ingredient retValue=top->ingred;

    NodeStack* novoTop=top->next;
    delete top;
    top=novoTop;
    return retValue;
}

void Stack::destroy(){
    while(!isEmpty()){
        pop();
    }
}

int Stack::size(){
    int counter=0;
    Stack s;
    s.init();
    while(!isEmpty()){
        s.push(pop());
        counter++;
    }
    while(!s.isEmpty()){
        push(s.pop());
    }
    return counter;
}
