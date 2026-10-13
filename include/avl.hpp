#ifndef AVL_HPP
#define AVL_HPP
#include "game.hpp"

struct NodoAvl {
    Order data {};
    int heigth {};

    NodoAvl *esq {nullptr};
    NodoAvl *dir {nullptr};

    /* Funções da struct */
    void inicializa(int d);
    void destruir();

    NodoAvl* inserir(int d);
    NodoAvl* remover(int cod);

    NodoAvl* buscar(int cod);

    void printEmOrdem();

    /* Funções auxiliares */
    NodoAvl* minimo();
    NodoAvl* rotDir();
    NodoAvl* rotEsq();
    NodoAvl* reequilibrar();
    void atualizarAltura();

};

int avlAltura(const NodoAvl* nodo);

int avlFb(const NodoAvl* nodo);


#endif
