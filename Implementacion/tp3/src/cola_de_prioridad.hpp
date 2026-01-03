//
// Created by kuurt on 6/25/2023.
//

#include "cola_de_prioridad.h"

template<typename T>
colaPrior<T>::colaPrior() : data(){}

template<typename T>
bool colaPrior<T>::vacia() const {
    return data.empty();
}

template<typename T>
void colaPrior<T>::encolar(T elemento) {
    if (data.count(elemento) > 0) {
        data[elemento] = data[elemento] + 1;
    } else {
        data[elemento] = 1;
    }
}

template<typename T>
T colaPrior<T>::proximo() const {
    return data.begin()->first;
}

template<typename T>
void colaPrior<T>::desencolar() {
    auto it = data.begin();

    if(it->second < 2){
        data.erase(it);
    } else {
        it->second = it->second - 1;
    }
}

template<typename T>
void colaPrior<T>::remover(T &clave) {
    data.erase(clave);
}

template<typename T>
void colaPrior<T>::encolarN(const T &elemento, Nat n) {
    if (data.count(elemento) > 0) {
        data[elemento] = data[elemento] + n;
    } else {
        data[elemento] = n;
    }
}
