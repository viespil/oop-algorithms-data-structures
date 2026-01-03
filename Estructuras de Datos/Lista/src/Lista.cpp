#include "Lista.h"
#include <cassert>

Lista::Lista() {
    length_ = 0, primero_ = nullptr, ultimo_ = nullptr;
}

Lista::Lista(const Lista& l) : Lista() {
    *this = l;
}

Lista::~Lista() {
    destruir_();
}

Lista& Lista::operator=(const Lista& aCopiar) {
    if (this == &aCopiar)
        return *this;
    this->destruir_();
    for(int i=0; i<aCopiar.longitud(); i++) {
        this->agregarAtras(aCopiar.iesimo(i));
    }
    return *this;
}

void Lista::agregarAdelante(const int& elem) {
    Nodo* nuevo = new Nodo(elem);
    if (primero_ == nullptr) {
        primero_=nuevo;
        ultimo_=nuevo;
    }
    else {
        primero_->anterior = nuevo;
        nuevo->siguiente = primero_;
        primero_ = nuevo;
    }
    length_++;
}

void Lista::agregarAtras(const int& elem) {
    Nodo* nuevo = new Nodo(elem);
    if (primero_ == nullptr) {
        primero_=nuevo;
        ultimo_=nuevo;
    }
    else {
        ultimo_->siguiente = nuevo;
        nuevo->anterior = ultimo_;
        ultimo_ = nuevo;
    }
    length_++;
}

Lista::Nodo::Nodo(const int& elem): data(elem), siguiente(nullptr), anterior(nullptr) {}

void Lista::eliminar(Nat i) {
    Nodo* p = primero_;
    for (int n=0; n<i && p!= nullptr; n++) {
        p = p->siguiente;
    }
    if (p == nullptr) {
        return;
    }
    if (i==0){
        primero_=p->siguiente;
    }
    else {
        (p->anterior)->siguiente = p->siguiente;
    }
    if (i == length_-1){
        ultimo_=p->anterior;
    }
    else {
        (p->siguiente)->anterior = p->anterior;
    }
    delete p;
    length_--;
}

int Lista::longitud() const {
    return length_;
}

const int& Lista::iesimo(Nat i) const {
    Nodo* aux = primero_;
    for (int n=0; aux != nullptr && n<i; n++) {
        aux = aux->siguiente;
    }
    return aux->data;
}

int& Lista::iesimo(Nat i) {
    Nodo* aux = primero_;
    for (int n=0; aux != nullptr && n<i; n++) {
        aux = aux->siguiente;
    }
    return aux->data;
}

void Lista::mostrar(ostream& o) {
    Nodo* aux = primero_;
    o << "[" <<" ";
    while(aux != nullptr) {
        o << aux->data << " ";
        aux = aux->siguiente;
    }
    o << "]";
}

void Lista::destruir_() {
    Nodo* aux = primero_;
    while (aux != nullptr ) {
        aux = aux->siguiente;
        delete primero_;
        length_--;
        primero_=aux;
    }
}
