#include "burgers_and_assorted.hpp"
#include <cmath>
#include <bits/stdc++.h>
#include "hash.hpp"

size_t ingredientHash(Ingredient ing, size_t size){
    return hash((int)ing.ingredient, size);
}

Ingredient charToIngredient(char c){
    Ingredient ret;
    ret.ingredient=c;
    ret.state=IngredientState::Prepared;
    ret.remainingTurns=0;
    return ret;
}

void deliverBurger(Hamburger& burg, Client& client, int& points, IngredientsHashMap& checker){
    checker.clear();
    client.timeOfDeliver=1;
    Stack clientBurger;
    clientBurger.init();
    Stack actualBurger;
    actualBurger.init();
    
    Stack auxClient;
    auxClient.init();
    Stack auxActual;
    auxActual.init();

    std::string::iterator i;
    for(NodeDList* aux=burg.bottom; aux!=nullptr; aux=aux->prev){
        if(aux==burg.bottom && aux->data.ingredient==Ingredients::BottomBread) continue;
        points+=Constants::PreparedIngredientPoints;
        switch(aux->data.state){
            case IngredientState::Rotten: points-=Constants::MajorIngredientPointLoss; break;
            case IngredientState::Burnt: points-=Constants::AverageIngredientPointLoss; break;
            case IngredientState::NeedPreparation: points-=Constants::AverageIngredientPointLoss; break;
            case IngredientState::HalfPrepared:
            case IngredientState::HalfPreparedFlipped: points-=Constants::MinorIngredientPointLoss; break;
        }
        actualBurger.push(aux->data);
    }
    for(i=client.order.order.begin(); i!=client.order.order.end(); ++i){
        clientBurger.push(charToIngredient(*i));
    }
    
    bool perfect=true;
    while(!clientBurger.isEmpty() && !actualBurger.isEmpty()){
        Ingredient a, b;
        a=clientBurger.pop(); b=actualBurger.pop();
        if(a.ingredient!=b.ingredient || a.state!=b.state){
            perfect=false;
        }
        auxClient.push(a); auxActual.push(b);
        
    }
    while(!clientBurger.isEmpty()){
        perfect=false;
        auxClient.push(clientBurger.pop());
    }
    while(!actualBurger.isEmpty()){
        perfect=false;
        auxActual.push(actualBurger.pop());
    }

    if(perfect){
        points+=Constants::PerfectBurger;
    }

    for(int i=0; !auxClient.isEmpty(); ++i){
        checker.insert(auxClient.pop(), i);
    }
    for(int i=0; !auxActual.isEmpty(); ++i){
        checker.check(auxActual.pop(), i);
    }

    points+=checker.calcPoints();
    points+=client.patience*Constants::PointsPerExtraPatience;
}

void IngredientsHashMap::init(size_t s){
    size=s;
    buckets=new IngredientsHashNode*[s];
    for(size_t i=0; i<s; i++){
        buckets[i]=nullptr;
    }
}

bool IngredientsHashMap::insert(Ingredient key, int index){
    size_t i = ingredientHash(key, size);
    for(IngredientsHashNode* current = buckets[i]; current != nullptr; current = current->next){
        if(current->data.ingredient==key.ingredient){
            current->targetAmount++;
            current->indices.insertEnd(index);
            return false;
        }
    }
    IngredientsHashNode* novo=new IngredientsHashNode;
    novo->data=key;
    novo->targetAmount=1;
    novo->indices.insertEnd(index);
    novo->next=buckets[i];
    buckets[i]=novo;
    return true;
}

bool IngredientsHashMap::check(Ingredient key, int index){
    size_t i = ingredientHash(key, size);
    for(IngredientsHashNode* current = buckets[i]; current != nullptr; current = current->next){
        if(current->data.ingredient==key.ingredient){
            current->amount++;
            current->indices.remove(current->indices.search(index));
            return true;
        }
    }
    IngredientsHashNode* novo=new IngredientsHashNode;
    novo->data=key;
    novo->amount=1;
    novo->indices.size=-1;
    novo->next=buckets[i];
    buckets[i]=novo;
    return false;
}

void IngredientsHashMap::clear(){
    for(size_t i=0; i<size; i++){
        for(IngredientsHashNode* current=buckets[i]; current!=nullptr; ){
            IngredientsHashNode* toDelete=current;
            current=current->next;
            toDelete->indices.destroy();
            delete toDelete;
        }
        buckets[i]=nullptr;
    }
}

void IngredientsHashMap::destroy(){
    clear();
    delete[] buckets;
    buckets=nullptr;
    size=0;
}

int IngredientsHashMap::calcPoints(){
    int points {0};
    for(int i=0; i<size; ++i){
        for(IngredientsHashNode* current = buckets[i]; current != nullptr; current = current->next){
            if(current->amount <= current->targetAmount)    
                points+=(int)((double)(Constants::MaxPointsIngredient*current->amount)/(double)current->targetAmount); //ignora status de Apodrecido etc, isso é calculado em deliverBurger
            else
                points-=(current->amount-current->targetAmount)*Constants::LossPointsPerMoreOrLessIngredients;
            if(current->amount==0){
                points-=Constants::LossPointsAdditionOfDifferentIngredient;
                continue;
            }
            if(current->indices.size==-1){
                points-=Constants::LossPointsAdditionOfDifferentIngredient;
            }
            else{
                points+=Constants::MaxPointsPerfectPositioningIngredients;
                points-=Constants::LossPointsPerIncorrectPositionOfIngredients*current->indices.size;
            }
        }
    }
    return points;
}

void IndicesArray::insertEnd(int entry){
    if (capacity == size){
        increaseSize();
    }
    // size aponta pro primeiro indice vazio
    data[size] = entry;
    ++size;
}

void IndicesArray::removeEnd(){
    if (size > 0){
       --size; 
    }
}

void IndicesArray::clear(){
    size = 0;
    resize(0);
}

void IndicesArray::destroy(){
    delete[] data;
    data = nullptr;
    size = 0;
    capacity = 0;
}

void IndicesArray::increaseSize(){
    int* temp {};
    // arbitrário, só pra n dar merda no inicio
    if (capacity < 5){
        temp = new int[capacity + 2];
        capacity += 2;
    }
    else{
        temp = new int[(int)(capacity*1.5)];
        capacity = (int)(capacity*1.5);
    }

    // copia os valores
    for (int i {0} ; i < size ; ++i){
        temp[i] = data[i];
    }

    delete[] data;
    data = temp;
}

void IndicesArray::resize(int newSize){
    if (newSize == size){
        return;
    }
    
    if (newSize <= 0){
        delete[] data;
        data = nullptr;
        size = 0;
        capacity = 0;
        return;
    }

    int* temp {new int[newSize]};
    int min {std::min(size, newSize)};
    
    for (int i {0} ; i < min ; ++i){
        temp[i] = data[i];
    }
    delete[] data;
    
    data = temp;
    size = newSize;
    capacity = newSize;
}

void IndicesArray::remove(int index){
    if(index<0 || index>=size){
        return;
    }

    for(int i=index+1; i<size; i++){
        data[i-1]=data[i];
    }
    --size;
}

int IndicesArray::search(int needle){
    for(int i=0; i<size; ++i){
        if (data[i]==needle){
            return i;
        }
    }
    return -1;
}