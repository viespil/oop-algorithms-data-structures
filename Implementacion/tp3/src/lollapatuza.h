#ifndef TP_LOLLA_LOLLAPATUZA_H
#define TP_LOLLA_LOLLAPATUZA_H

#include <set>
#include "cola_de_prioridad.h"
#include "tipos.h"
#include "puesto.h"
#include <tuple>

//Tupla <idpuesto, puntero(puesto)>
struct idPuntero {
    IdPuesto id;
    Puesto* punteroP;

    bool operator<(const idPuntero& other) const {
        return id < other.id;
    }
};

//Cambio a cola de prioridad de tipo <idpuesto, puntero(puesto)>
struct Consumos {
    Nat gastoTotal;
    map<Producto , colaPrior<idPuntero>> sinDescuento;
};

struct idstock {
    IdPuesto id;
    Nat cs;

    //Relacion de orden total estricto entre tipos "idstock"
    bool operator<(const idstock& other) const {
        if (cs == other.cs) {
            return id < other.id;
        }
        else {
            return cs < other.cs;
        }
    }
};

class Lollapatuza {
public:
    Lollapatuza(const map<IdPuesto, Puesto>&, const set<Persona>&);

    const set<Persona>& personasLolla() const;
    map<IdPuesto, Puesto*> obtenerPuestosLolla() const;
    void registrarCompra(IdPuesto, Persona, Producto, Nat);
    void hackear(Persona, Producto);
    Nat gastoTotal(Persona) const;
    Persona gastoMas() const;
    IdPuesto menorStock(Producto) const;

    ~Lollapatuza();

private:
    //Variables de instancia privadas
    map<Persona, Consumos> Personas;
    map<IdPuesto, Puesto*> Puestos;
    map<Nat, colaPrior<Persona>> rankingGastos;
    map<Producto, colaPrior<idstock>> rankingStock;
    Persona masGasto;
    set<Persona> cp;
    //La variable "cp", que no estaba en nuestro diseño, tuvimos que agregarla para poder devolver el conjunto de personas
    // que pide la fachada

    //Funciones miembro privadas para la creacion de nuestro Lollapatuza
    map<IdPuesto, Puesto*> completarInformacionDePuestos(const map<IdPuesto, Puesto>& puestos) const;
    tuple<map<Persona, Consumos>, map<Nat, colaPrior<Persona>>, Persona> completarInformacionDePersonas(const set<Persona>& personas);
    map<Producto, colaPrior<idstock>> completarInformacionDeItems(const map<IdPuesto, Puesto>& puestos) const;

    //Funciones auxiliares de uso privado que actualizan y desactualizan los datos de los puestos y personas
    // cuando hay una compra o hackeo
    void sacarDelRankingTemporalmente(Persona p);
    void actualizarRankingGastos(Persona p);
    void sacarDelRankingStockTemporalmente(IdPuesto p, Producto i, Nat s);
    void actualizarRankingStock(IdPuesto p, Producto i, Nat s);
};


#endif //TP_LOLLA_LOLLAPATUZA_H
