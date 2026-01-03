template<class T>
Conjunto<T>::Nodo::Nodo(T const& v) : valor(v), izq(nullptr), der(nullptr), cant(0) {}

template <class T>
Conjunto<T>::Conjunto() {
    cardinal_ = 0, _raiz = nullptr;
}

template <class T>
Conjunto<T>::~Conjunto() {
    destruir(_raiz);
}

template <class T>
bool Conjunto<T>::pertenece(const T& clave) const {
    Nodo* rtemp = _raiz;
    while (rtemp != nullptr) {
        if (rtemp->valor == clave) { return true; }
        else {
            if (clave < rtemp->valor) {
                rtemp = rtemp->izq;
            }
            else {
                rtemp = rtemp->der;
            }
        }
    }
    return false;
}

template <class T>
void Conjunto<T>::insertar(const T& clave) {
    if (!pertenece(clave)) {
        Nodo* aux = new Nodo(clave);
        if (_raiz == nullptr) {
            _raiz = aux;
            cardinal_++;
        }
        Nodo* rtemp = _raiz;
        while (rtemp->valor != clave) {
            rtemp->cant++;
            if (clave < rtemp->valor) {
                if (rtemp->izq == nullptr) {
                    rtemp->izq = aux;
                    cardinal_++;
                }
                rtemp = rtemp->izq;
            }
            else {
                if (rtemp->der == nullptr) {
                    rtemp->der = aux;
                    cardinal_++;
                }
                rtemp = rtemp->der;
            }
        }
    }
}

template <class T>
void Conjunto<T>::remover(const T& valor) {
    if (cardinal_ == 1 && valor == _raiz->valor) {
        delete _raiz;
        _raiz = nullptr;
        cardinal_--;
    }
    else {
        eliminar(nullptr, "", _raiz, valor);
    }
}

template <class T>
const T& Conjunto<T>::siguiente(const T& clave) {
    static vector<T> v(cardinal_);
    inOrder(_raiz, v, 0);
    for (int i = 0; i<v.size(); i++) {
        if (v[i] == clave)
            return v[i+1];
    }
}

template <class T>
const T& Conjunto<T>::minimo() const {
    return minimolocal(_raiz);
}

template <class T>
const T& Conjunto<T>::maximo() const {
    return maximolocal(_raiz);
}

template <class T>
unsigned int Conjunto<T>::cardinal() const {
    return cardinal_;
}

template<class T>
void Conjunto<T>::destruir(Conjunto::Nodo *n) {
    if (n != nullptr) {
        destruir(n->izq);
        destruir(n->der);
        delete n;
    }
}

template<class T>
const T &Conjunto<T>::minimolocal(Conjunto::Nodo *n) const {
    while (n->izq != nullptr) {
        n = n->izq;
    }
    return n->valor;
}

template<class T>
const T &Conjunto<T>::maximolocal(Conjunto::Nodo *n) const {
    while (n->der != nullptr) {
        n = n->der;
    }
    return n->valor;
}

template<class T>
int Conjunto<T>::cantIzq(Conjunto::Nodo *n) {
    if (n->izq == nullptr)
        return 0;
    else
        return ((n->izq)->cant) + 1;
}

template<class T>
void Conjunto<T>::inOrder(Conjunto::Nodo *n, vector<T> &v, int cantAnt) {
    int indice = cantIzq(n) + cantAnt;
    v[indice] = n->valor;

    if (n->izq != nullptr) {
        inOrder(n->izq, v, cantAnt);
    }
    if (n->der != nullptr) {
        inOrder(n->der, v, indice + 1);
    }
}

template<class T>
void Conjunto<T>::eliminar(Conjunto::Nodo* padre, const string& dir, Conjunto::Nodo* n, const T &valor) {
    if (n->valor == valor) {
        if (n->izq == nullptr && n->der == nullptr) {
            delete n;
            cardinal_--;
            if (dir == "IZQ") {
                padre->izq = nullptr;
            }
            else
                padre->der = nullptr;
        }
        else {
            if (n->der != nullptr) {
                n->valor = minimolocal(n->der);
                eliminar(n, "DER", n->der, n->valor);
            }
            else {
                n->valor = maximolocal(n->izq);
                eliminar(n, "IZQ", n->izq, n->valor);
            }
        }
    }
    else {
        n->cant--;
        if (n->valor > valor) {
            eliminar(n, "IZQ", n->izq, valor);
        }
        else
            eliminar(n, "DER", n->der, valor);
    }
}

template <class T>
void Conjunto<T>::mostrar(std::ostream&) const {
    assert(false);
}
