//
// Created by kuurt on 6/25/2023.
//

#ifndef TP_LOLLA_COLA_DE_PRIORIDAD_H
#define TP_LOLLA_COLA_DE_PRIORIDAD_H

#include <map>
#include "tipos.h"

template<typename T>
class colaPrior {
public:
    colaPrior();

    bool vacia() const;
    void encolar(T);
    T proximo() const;
    void desencolar();
    void remover(T&);
    void encolarN(const T& elemento, Nat n);

private:
    map<T, Nat> data;
};

#include "cola_de_prioridad.hpp"

#endif //TP_LOLLA_COLA_DE_PRIORIDAD_H
