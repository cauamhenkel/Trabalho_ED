#include "avl.hpp"

Order Orders::search(int code){
    ++searches;
    Timer t;
    timer_iniciar(&t);
    NodeAvl* result {searchAvl(data, code, comparisons)};
    time+=timer_parar(&t);
    if (result == nullptr){
        return Order{-1, ""};
    }
    return result->data;
}

void Orders::insert(const Order& newData){
    if (data == nullptr){
        maxValue = newData.code;
        minValue = newData.code;
    }
    
    data = insertAvl(data, newData, numRotations, numNodes);

    if (newData.code > maxValue){
        maxValue = newData.code;
    }
    if (newData.code < minValue){
        minValue = newData.code;
    }
}

void Orders::remove(int code){
    numNodes--;
    //nn atualizamos maxValue nem MinValue pq é chato pra caralho fazer isso.
    data = removeAvl(data, code, numRotations);
}

void Orders::destroy(){
    numNodes=0;
    numRotations=0;
    comparisons=0;
    searches=0;
    time=0;
    data = destroyAvl(data);
}

void Orders::printInOrder(){
    printInOrderAvl(data);
}

/* Funções do NodeAvl */
NodeAvl* insertAvl(NodeAvl* node, const Order& data, int& numRots, int& numNodes){
    
    if (node == nullptr){
        numNodes++;
        NodeAvl* newNode {new NodeAvl};
        newNode->data = data;
        newNode->height = 0;
        newNode->left = nullptr;
        newNode->right = nullptr;
        return newNode;
    }
    if (data.code < node->data.code){
        node->left = insertAvl(node->left, data, numRots, numNodes);
    }
    else if (data.code > node->data.code){
        node->right = insertAvl(node->right, data, numRots, numNodes);
    }
    else{
        return node;
    }
    return rebalanceAvl(node, numRots);
}

NodeAvl* searchAvl(NodeAvl* node, int code, int& comps){
    if (node == nullptr){
        return nullptr;
    }
    comps++; //independente da comparação a seguir dar certo temos q aumentar o numero de comparações feitas
    if (node->data.code == code){
        return node;
    }
    comps++; //mesma coisa aqui
    if (node->data.code > code){
        return searchAvl(node->left, code, comps);
    }
    return searchAvl(node->right, code, comps);
}

NodeAvl* removeAvl(NodeAvl* node, int code, int& numRots){
    if (node == nullptr){
        return nullptr;
    }
    if (node->data.code > code){
        node->left = removeAvl(node->left, code, numRots);
    }
    else if (node->data.code < code){
        node->right = removeAvl(node->right, code, numRots);
    }
    else{
        if (node->left == nullptr){
            NodeAvl* son {node->right};
            delete node;
            return son;
        }
        if (node->right == nullptr){
            NodeAvl* son {node->left};
            delete node;
            return son;
        }
        NodeAvl* sucessor {minimumAvl(node->right)};
        node->data = sucessor->data;
        node->right = removeAvl(node->right, sucessor->data.code, numRots);
    }
    return rebalanceAvl(node, numRots);
}

NodeAvl* destroyAvl(NodeAvl* node){
    if (node == nullptr){
        return nullptr;
    }
    node->left = destroyAvl(node->left);
    node->right = destroyAvl(node->right);
    delete node;
    return nullptr;
}

void printInOrderAvl(NodeAvl* node){
    if (node == nullptr){
        return;
    }
    printInOrderAvl(node->left);
    std::cout << "[Codigo: " << node->data.code << "] - [Pedido: " << node->data.order << "]\n";
    printInOrderAvl(node->right);
}

/* Funções auxiliares do NodeAvl */
int avlHeight(const NodeAvl* node){
    if (node == nullptr){
        return -1;
    } 
    return node->height;
}

int avlFb(const NodeAvl* node){
    if (node == nullptr){
        return 0;
    }
    return avlHeight(node->left) - avlHeight(node->right);
}

void updateHeightAvl(NodeAvl* node){
    int leftHeight = avlHeight(node->left);
    int rightHeight = avlHeight(node->right);
    if(leftHeight > rightHeight){
        node->height = 1 + leftHeight;
    } else{
        node->height = 1 + rightHeight;
    }
}

NodeAvl* rotRightAvl(NodeAvl* node){
    NodeAvl* x = node->left;
    NodeAvl* B = x->right;
    x->right = node;
    node->left = B;

    updateHeightAvl(node);
    updateHeightAvl(x);
    return x;
}

NodeAvl* rotLeftAvl(NodeAvl* node){
    NodeAvl* y = node->right;
    NodeAvl* B = y->left;
    y->left = node;
    node->right = B;

    updateHeightAvl(node);
    updateHeightAvl(y);
    return y;
}

NodeAvl* rebalanceAvl(NodeAvl* node, int& numRots){
    updateHeightAvl(node);
    int fb = avlFb(node);

    if(fb == 2 && avlFb(node->left) >= 0){
        numRots++;
        return rotRightAvl(node);
    }
    
    if(fb == -2 && avlFb(node->right) <= 0){
        numRots++;
        return rotLeftAvl(node);
    }

    if(fb == 2){
        numRots+=2;
        node->left = rotLeftAvl(node->left);
        return rotRightAvl(node);
    }

    if(fb == -2){
        numRots+=2;
        node->right = rotRightAvl(node->right);
        return rotLeftAvl(node);
    }

    return node;
}

NodeAvl* minimumAvl(NodeAvl* node){
    while (node->left != nullptr){
        node = node->left;
    }
    return node;
}