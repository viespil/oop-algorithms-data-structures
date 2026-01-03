#include "puesto.h"


Puesto::Puesto(const Menu& m, const Stock& s, const Promociones& p) : precios(m), stock(s), descuentos(p) {}

Nat Puesto::obtenerStock(Producto prod) const {
    return stock.at(prod);
}

Nat Puesto::obtenerDescuento(Producto prod, Nat cant) const {
    if (descuentos.count(prod) == 0) {
        return 0;
    }

    auto it = descuentos.at(prod).cbegin();
    Nat res = 0;

    while(it != descuentos.at(prod).cend() && it->first <= cant) {
        res = it->second;
        it++;
    }

    return res;
}

Nat Puesto::obtenerGasto(Persona p) const {
    if (comprasPersona.count(p) == 0) {
        return 0;
    }
    return comprasPersona.at(p).gastoTotal;
}

void Puesto::Vender(Persona per, Producto prod, Nat cant) {
    Nat desc = obtenerDescuento(prod, cant);
    Nat costoTotal = precios[prod] * (100 - desc) / 100 * cant;

    //Si la persona nunca habia comprado antes, inicializa la compra en 0, y registra el $$ gastado
    if (comprasPersona.count(per) == 0)
        comprasPersona[per] = Compras();
    comprasPersona[per].gastoTotal += costoTotal;

    stock[prod] = stock[prod] - cant;

    //Agrega en la cola de item correspondiente, segun descuento, la cantidad vendida
    if (desc == 0) {
        comprasPersona[per].comprasSinDescuento[prod].push(cant);

    } else {
        comprasPersona[per].comprasConDescuento[prod].push(cant);

    }
}

void Puesto::olvidarItem(Persona per, Producto prod) {
    Compras& consumoPersona = comprasPersona[per];

    //Modifica el stock y el gasto total
    stock[prod]++;
    consumoPersona.gastoTotal -= precios[prod];

    //Modifica la cantidad comprada del item
    Nat& proximo = consumoPersona.comprasSinDescuento[prod].front();
    proximo--;
    if (proximo == 0)
        consumoPersona.comprasSinDescuento[prod].pop();
}

Nat Puesto::obtenerPrecio(Producto p) const {
    return this->precios.at(p);
}

const Stock &Puesto::obtenerStockTotal() const {
    return this->stock;
}
