#include "string_map.h"

template <typename T>
string_map<T>::string_map(){
    _size = 0, raiz = new Nodo();
}

template <typename T>
string_map<T>::string_map(const string_map<T>& aCopiar) : string_map() { *this = aCopiar; } // Provisto por la catedra: utiliza el operador asignacion para realizar la copia.

template <typename T>
string_map<T>& string_map<T>::operator=(const string_map<T>& d) {
    if (this == &d)
        return *this;
    for (string p: d.keys()) {
        this->insert(make_pair(p, d.at(p)));
    }
    return *this;
}

template <typename T>
string_map<T>::~string_map(){
    DestroyRecursive(raiz);
}

template <typename T>
T& string_map<T>::operator[](const string& clave){
    // COMPLETAR
}


template <typename T>
int string_map<T>::count(const string& clave) const{
    Nodo* aux = raiz;
    for (char i : clave) {
        if (aux->siguientes[int (i)] == nullptr) {
            return 0;
        }
        aux = aux->siguientes[int (i)];
    }
    return aux->definicion != nullptr;
}

template <typename T>
const T& string_map<T>::at(const string& clave) const {
    Nodo* aux = raiz;
    for (int i = 0; i < clave.length(); i++) {
        int pos = int(clave[i]);
        if (i == clave.length() - 1) {
            return *((aux->siguientes[pos])->definicion);
        } else {
            aux = aux->siguientes[pos];
        }
    }
}

template <typename T>
T& string_map<T>::at(const string& clave) {
    Nodo* aux = raiz;
    for (int i = 0; i < clave.length(); i++) {
        int pos = int(clave[i]);
        if (i == clave.length() - 1) {
            return *((aux->siguientes[pos])->definicion);
        } else {
            aux = aux->siguientes[pos];
        }
    }
}

template <typename T>
void string_map<T>::erase(const string& clave) {
    Nodo* rep = raiz;
    Nodo* ultimo = raiz;
    int p = 0;
    int i = 0;
    while (i < clave.length() -1) {
        if (rep->definicion != nullptr || cantHijos(rep) > 1) {
            ultimo = rep;
            p = i;
        }
        rep = rep->siguientes[int (clave[i])];
        i++;
    }
    rep = rep->siguientes[int (clave[i])];
    delete(rep->definicion);
    rep->definicion = nullptr;
    if (cantHijos(rep) > 0) {
        return;
    }
    else {
        rep = ultimo->siguientes[int (clave[p])];
        ultimo->siguientes[int (clave[p])] = nullptr;
        ultimo = rep;
        for (char k: clave.substr(p+1)) {
            rep = rep->siguientes[int (k)];
            delete(ultimo);
            ultimo = rep;
        }
        delete(ultimo);
    }
    _claves.erase(clave);
    _size--;
}

template <typename T>
int string_map<T>::size() const{
    return _size;
}

template <typename T>
bool string_map<T>::empty() const{
    return _size == 0;
}

template<typename T>
void string_map<T>::insert(const pair<string, T> &clave) {
    Nodo* aux = raiz;
    string palabra = clave.first;
    T* def = new T (clave.second);
    for (int i = 0; i < palabra.length(); i++) {
        int pos = int(palabra[i]);
        if (i == (palabra.length())-1) {
            if ((aux->siguientes[pos]) != nullptr) {
                if (aux->siguientes[pos]->definicion != nullptr)
                    delete(aux->siguientes[pos]->definicion);
                (aux->siguientes[pos])->definicion = def;
            }
            else
                aux->siguientes[pos] = new Nodo(def);
            _claves.insert(palabra);
        }
        else {
            if (aux->siguientes[pos] == nullptr) {
                aux->siguientes[pos] = new Nodo();
            }
            aux = aux->siguientes[pos];
        }
    }
    _size++;
}

template<typename T>
int string_map<T>::cantHijos(string_map::Nodo *nodo) {
    int res = 0;
    for (Nodo* sig : nodo->siguientes) {
        if (sig != nullptr) {
            res++;
        }
    }
    return res;
}

template<typename T>
void string_map<T>::DestroyRecursive(Nodo* n) {
    if (n != nullptr) {
        for (Nodo* sig : n->siguientes) {
            DestroyRecursive(sig);
        }
        if (n->definicion != nullptr)
            delete(n->definicion);
        delete n;
    }
}

template<typename T>
std::set<string> string_map<T>::keys() const {
    return _claves;
}
