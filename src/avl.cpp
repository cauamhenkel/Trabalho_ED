#include "avl.hpp"

int avlHeight(const NodeAvl* node){
    if (node == nullptr) return -1;
    return node->height;
}

int avlFb(const NodeAvl* node) {
    if (node==nullptr) return 0;
    return avlHeight(node->left) - avlHeight(node->right);
}

void NodeAvl::initialize(Order d){
    data=d;
    left=nullptr;
    right=nullptr;
    height=0;
}

void NodeAvl::updateHeight(){
    int ae = avlHeight(left);
    int ad = avlHeight(right);
    if(ae > ad){
        height=1+ae;
    } else {
        height=1+ad;
    }
}

NodeAvl* NodeAvl::rotRight(){
    NodeAvl* x=left;
    NodeAvl* B=x->right;
    x->right=this;
    left=B;

    updateHeight();
    x->updateHeight();
    return x;
}

NodeAvl* NodeAvl::rotLeft(){
    NodeAvl* y=right;
    NodeAvl* B=y->left;
    y->left=this;
    right=B;

    updateHeight();
    y->updateHeight();
    return y;
}

NodeAvl* NodeAvl::rebalance(){
    updateHeight();
    int fb = avlFb(this);

    if(fb==2 && avlFb(left)>=0){
        return rotRight();
    }
    
    if(fb==-2 && avlFb(right) <=0){
        return rotLeft();
    }

    if(fb==2){
        left=left->rotLeft();
        return rotRight();
    }

    if(fb==-2){
        right=right->rotRight();
        return rotLeft();
    }

    return this;
}

void NodeAvl::insert(Order d){
    this=insertAux(d);
}

void NodeAVL::remove(int cod){
    this=removeAux(cod);
}

NodeAvl* NodeAvl::insertAux(Order d){
    if(d.code<data.code){
        if(left==nullptr){left=new NodeAvl; left->initialize(d);}
        else left=left->insertAux(d);
    }
    else if (d.code>data.code){
        if(right==nullptr){right=new NodeAvl; right->initialize(d);}
        else right=right->insertAux(d);
    }
    else{
        return this;
    }
    return rebalance();
}
NodeAvl* NodeAvl::minimum(){
    if(left==nullptr){
        return this;
    }
    return left->minimum();
}
NodeAvl* NodeAvl::removeAux(int cod){
    if(cod<data.code){
        if(left!=nullptr){
            left=left->remove(cod);
        }
        else{
            return this;
        }
    }
    else if(cod>data.code){
        if(right!=nullptr){
            right=right->remove(cod);
        }
        else{
            return this;
        }
    }
    else{
        if(left==nullptr){
            NodeAvl* son = right;
            delete this;
            return son;
        }
        if(right==nullptr){
            NodeAvl* son = left;
            delete this;
            return son;
        }
        NodeAvl* successor = right->minimum();
        data=successor->data;
        right=right->remove(successor->data);
    }

    return rebalance();
}

NodeAvl* NodeAvl::search(int cod){
    if(cod==data.code){return this;}
    if(cod<data.code){
        if(left!=nullptr){
            return left->search(cod);
        }
        else{
            return nullptr;
        }
    }
    if(right!=nullptr){
        return right->search(cod);
    }
    else{
        return nullptr;
    }
}

void NodeAvl::destroy(){
    if(left!=nullptr){
        left->destroy();
    }
    if(right!=nullptr){
        right->destroy();
    }
    delete this;
}
void NodeAvl::printInOrder(){
    if(left!=nullptr)
        left->printInOrder();
    std::cout << data;
    if(right!=nullptr)
        right->printInOrder();
}