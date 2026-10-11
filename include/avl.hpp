#ifndef AVL_HPP
#define AVL_HPP
#include <iostream>
struct NodoAvl;

int avlAltura(const NodoAvl* nodo);

int avlFb(const NodoAvl* nodo);

struct NodoAvl {
    int dado;
    NodoAvl *esq;
    NodoAvl *dir;
    int altura;

    void inicializa(int d);

    void atualizarAltura();

    NodoAvl* rotDir();
    
    NodoAvl* rotEsq();

    NodoAvl* reequilibrar();

    NodoAvl* inserir(int d);

    NodoAvl* minimo();

    NodoAvl* remover(int cod);

    NodoAvl* buscar(int cod);

    void destruir();

    void printEmOrdem();

};

#endif