#ifndef TP_LOLLA_PUESTO_H
#define TP_LOLLA_PUESTO_H

#include <queue>
#include "tipos.h"

class Puesto {
public:
    explicit Puesto(const Menu&, const Stock&, const Promociones&);

    Nat obtenerStock(Producto) const;
    Nat obtenerDescuento(Producto, Nat) const;
    Nat obtenerGasto(Persona) const;
    void Vender(Persona, Producto, Nat);
    void olvidarItem(Persona, Producto);
    Nat obtenerPrecio(Producto) const;
    const Stock& obtenerStockTotal() const;

private:
    struct Compras {
        Compras(): gastoTotal(0), comprasSinDescuento(), comprasConDescuento() {};

        Nat gastoTotal;
        map<Producto, queue<Nat>> comprasSinDescuento;
        map<Producto, queue<Nat>> comprasConDescuento;
    };

    Stock stock;
    Menu precios;
    Promociones descuentos;
    map<Persona, Compras> comprasPersona;
};

#endif //TP_LOLLA_PUESTO_H

