#include "avl.hpp"

int avlAltura(const NodoAvl* nodo) {
    if (nodo == nullptr) return -1;
    return nodo->altura;
}

int avlFb(const NodoAvl* nodo) {
    if (nodo==nullptr) return 0;
    return avlAltura(nodo->esq) - avlAltura(nodo->dir);
}

void NodoAvl::inicializa(int d){
    dado=d;
    esq=nullptr;
    dir=nullptr;
    altura=0;
}

void NodoAvl::atualizarAltura(){
    int ae = avlAltura(esq);
    int ad = avlAltura(dir);
    if(ae > ad){
        altura=1+ae;
    } else {
        altura=1+ad;
    }
}

NodoAvl* NodoAvl::rotDir(){
    NodoAvl* x=esq;
    NodoAvl* B=x->dir;
    x->dir=this;
    esq=B;

    atualizarAltura();
    x->atualizarAltura();
    return x;
}

NodoAvl* NodoAvl::rotEsq(){
    NodoAvl* y=dir;
    NodoAvl* B=y->esq;
    y->esq=this;
    dir=B;

    atualizarAltura();
    y->atualizarAltura();
    return y;
}

NodoAvl* NodoAvl::reequilibrar(){
    atualizarAltura();
    int fb = avlFb(this);

    if(fb==2 && avlFb(esq)>=0){
        return rotDir();
    }
    
    if(fb==-2 && avlFb(dir) <=0){
        return rotEsq();
    }

    if(fb==2){
        esq=esq->rotEsq();
        return rotDir();
    }

    if(fb==-2){
        dir=dir->rotDir();
        return rotEsq();
    }

    return this;
}

NodoAvl* NodoAvl::inserir(int d){
    if(d<dado){
        if(esq==nullptr){esq=new NodoAvl; esq->inicializa(d);}
        else esq=esq->inserir(d);
    }
    else if (d>dado){
        if(dir==nullptr){dir=new NodoAvl; dir->inicializa(d);}
        else dir=dir->inserir(d);
    }
    else{
        return this;
    }
    return reequilibrar();
}
NodoAvl* NodoAvl::minimo(){
    if(esq==nullptr){
        return this;
    }
    return esq->minimo();
}
NodoAvl* NodoAvl::remover(int cod){
    if(cod<dado){
        if(esq!=nullptr){
            esq=esq->remover(cod);
        }
        else{
            return this;
        }
    }
    else if(cod>dado){
        if(dir!=nullptr){
            dir=dir->remover(cod);
        }
        else{
            return this;
        }
    }
    else{
        if(esq==nullptr){
            NodoAvl* filho = dir;
            delete this;
            return filho;
        }
        if(dir==nullptr){
            NodoAvl* filho = esq;
            delete this;
            return filho;
        }
        NodoAvl* sucessor = dir->minimo();
        dado=sucessor->dado;
        dir=dir->remover(sucessor->dado);
    }

    return reequilibrar();
}

NodoAvl* NodoAvl::buscar(int cod){
    if(cod==dado){return this;}
    if(cod<dado){
        if(esq!=nullptr){
            return esq->buscar(cod);
        }
        else{
            return nullptr;
        }
    }
    if(dir!=nullptr){
        return dir->buscar(cod);
    }
    else{
        return nullptr;
    }
}

void NodoAvl::destruir(){
    if(esq!=nullptr){
        esq->destruir();
    }
    if(dir!=nullptr){
        dir->destruir();
    }
    delete this;
}
void NodoAvl::printEmOrdem(){
    if(esq!=nullptr)
        esq->printEmOrdem();
    std::cout << dado;
    if(dir!=nullptr)
        dir->printEmOrdem();
}