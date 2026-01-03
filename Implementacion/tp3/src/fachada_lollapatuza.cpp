#include "fachada_lollapatuza.h"


FachadaLollapatuza::FachadaLollapatuza(const set<Persona>& personas, const map<IdPuesto, aed2_Puesto>& infoPuestos)
        : lolla(infoPuestosToPuestos(infoPuestos), personas) {
}

map<IdPuesto, Puesto> FachadaLollapatuza::infoPuestosToPuestos(const map<IdPuesto, aed2_Puesto>& infoPuestos) const {
    map<IdPuesto, Puesto> puestosConvertidos;
    for (const auto & infP : infoPuestos) {
        const IdPuesto& id = infP.first;
        const Menu& m = infP.second.menu;
        const Stock& s = infP.second.stock;
        const Promociones& p = infP.second.promociones;
        puestosConvertidos.insert(make_pair(id, Puesto(m, s, p)));
    }
    return puestosConvertidos;
}

void FachadaLollapatuza::registrarCompra(Persona persona, Producto producto, Nat cant, IdPuesto idPuesto) {
    lolla.registrarCompra(idPuesto, persona, producto, cant);
}

void FachadaLollapatuza::hackear(Persona persona, Producto producto) {
    lolla.hackear(persona, producto);
}

Nat FachadaLollapatuza::gastoTotal(Persona persona) const {
    return lolla.gastoTotal(persona);
}

Persona FachadaLollapatuza::mayorGastador() const {
    return lolla.gastoMas();
}

IdPuesto FachadaLollapatuza::menorStock(Producto producto) const {
    return lolla.menorStock(producto);
}

const set<Persona>& FachadaLollapatuza::personas() const {
    return lolla.personasLolla();
}

Nat FachadaLollapatuza::stockEnPuesto(IdPuesto idPuesto, const Producto &producto) const {
    Puesto pc = *(lolla.obtenerPuestosLolla()).at(idPuesto);
    return pc.obtenerStock(producto);
}

Nat FachadaLollapatuza::descuentoEnPuesto(IdPuesto idPuesto, const Producto &producto, Nat cantidad) const {
    Puesto pc = *(lolla.obtenerPuestosLolla()).at(idPuesto);
    return pc.obtenerDescuento(producto, cantidad);
}

Nat FachadaLollapatuza::gastoEnPuesto(IdPuesto idPuesto, Persona persona) const {
    Puesto pc = *(lolla.obtenerPuestosLolla()).at(idPuesto);
    return pc.obtenerGasto(persona);
}

set<IdPuesto> FachadaLollapatuza::idsDePuestos() const {
    set<IdPuesto> idpc;
    map<IdPuesto, Puesto*> pc = lolla.obtenerPuestosLolla();
    for (auto pst : pc) {
        idpc.insert(pst.first);
    }
    return idpc;
}
