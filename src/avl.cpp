#include "avl.hpp"

NodeAvl* NodeAvl::insert(Order& newData){
    if(newData.code < data.code){
        if (left == nullptr){
            left = initialize(newData);
        }
        else{
            left = left->insert(newData);
        }
    } 
    else if (newData.code > data.code){
        if (right == nullptr){
            right = initialize(newData);
        }
        else{
            right = right->insert(newData);
        }
    }
    else{
        return this;
    }
    return rebalance();
}

NodeAvl* NodeAvl::search(int code){
    if(code == data.code){
        return this;
    }
    if(code < data.code){
        if(left != nullptr){
            return left->search(code);
        }
        else{
            return nullptr;
        }
    }
    if(right != nullptr){
        return right->search(code);
    }
    else{
        return nullptr;
    }
}

NodeAvl* NodeAvl::remove(int code){
    if(code < data.code){
        if(left != nullptr){
            left = left->remove(code);
        }
        else{
            return this;
        }
    }
    else if(code > data.code){
        if(right != nullptr){
            right = right->remove(code);
        }
        else{
            return this;
        }
    }
    else{
        if(left == nullptr){
            NodeAvl* son = right;
            delete this;
            return son;
        }
        if(right == nullptr){
            NodeAvl* son = left;
            delete this;
            return son;
        }
        NodeAvl* successor = right->minimum();
        data = successor->data;
        right = right->remove(data.code);
    }

    return rebalance();
}

void NodeAvl::destroy(){
    if(left != nullptr){
        left->destroy();
    }
    if(right != nullptr){
        right->destroy();
    }
    delete this;
}
void NodeAvl::printInOrder(){
    if(left != nullptr)
        left->printInOrder();

    std::cout << "[Codigo: " << data.code << "] - [Pedido: " << data.order << "]\n";

    if(right != nullptr)
        right->printInOrder();
}

void NodeAvl::updateHeight(){
    int leftHeight = avlHeight(left);
    int rightHeight = avlHeight(right);
    if(leftHeight > rightHeight){
        height = 1 + leftHeight;
    } else{
        height = 1 + rightHeight;
    }
}

NodeAvl* NodeAvl::minimum(){
    if(left == nullptr){
        return this;
    }
    return left->minimum();
}

NodeAvl* NodeAvl::rotRight(){
    NodeAvl* x = left;
    NodeAvl* B = x->right;
    x->right = this;
    left = B;

    updateHeight();
    x->updateHeight();
    return x;
}

NodeAvl* NodeAvl::rotLeft(){
    NodeAvl* y = right;
    NodeAvl* B = y->left;
    y->left = this;
    right = B;

    updateHeight();
    y->updateHeight();
    return y;
}

NodeAvl* NodeAvl::rebalance(){
    updateHeight();
    int fb = avlFb(this);

    if(fb == 2 && avlFb(left) >= 0){
        return rotRight();
    }
    
    if(fb == -2 && avlFb(right) <= 0){
        return rotLeft();
    }

    if(fb == 2){
        left = left->rotLeft();
        return rotRight();
    }

    if(fb == -2){
        right = right->rotRight();
        return rotLeft();
    }

    return this;
}

NodeAvl* initialize(Order& data){
    NodeAvl* newNode {new NodeAvl};
    newNode->data = data;
    newNode->height = 0;
    newNode->left = nullptr;
    newNode->right = nullptr;
    return newNode;
}

int avlHeight(const NodeAvl* node){
    if (node == nullptr){
        return -1;
    } 
    return node->height;
}

int avlFb(const NodeAvl* node) {
    if (node == nullptr){
        return 0;
    }
    return avlHeight(node->left) - avlHeight(node->right);
}